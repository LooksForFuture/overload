#include <gamedef.h>
#include <glut.h>
#include <r_main.h>
#include <editor.h>
#include <gmath.h>

#include <physics.h>

#include <input.h>
#include <kb_input.h>

#include <all_components.h>
#include <entity.h>
#include <component_interfaces.h>
#include <transform.h>
#include <srender.h>
#include <collider.h>
#include <intent.h>
#include <actuator.h>
#include <status.h>

#include <SDL2/SDL.h>

#include <stdio.h>
#include <string.h>

#define PI 3.14159265358979323846f
#define CAM_DEAD_ZONE 1.0f

#define return_defer(val) do { result = (val); goto defer; } while (0)

static InputProfileStruct game_input;

#ifndef NO_EDITOR
static SDL_Window *game_window = NULL;
static SDL_Renderer *game_renderer = NULL;
static SDL_Texture *game_texture = NULL;
#endif

static GameTexture player_texture = NULL;

void cleanup(void)
{

	#ifndef NO_EDITOR
	SDL_DestroyTexture(game_texture);
	editor_shutdown();
	#endif

	shutdown_all_components();
	kb_input_shutdown();
	ph_shutdown();
	shutdown_entities();
	r_shutdown();
	glut_shutdown();
}

int main(void)
{
	bool quit = false;
	Entity player, camera;

	InputMapper input_mappers[] = {
		(InputMapper){"kb & mouse", kb_input_update},
	};

#ifndef NO_EDITOR
	bool game_focused = false;
#endif

	atexit(cleanup);

	glut_init();
	r_init();
	init_entities();
	ph_init();
	kb_input_init();
	init_all_components();

	#ifndef NO_EDITOR
	game_window = r_get_window();
	game_renderer = r_get_renderer();
	editor_init(game_window, game_renderer);
	#endif

	start_all_components();

	#ifndef NO_EDITOR
	game_texture = SDL_CreateTexture(
		game_renderer,
		SDL_PIXELFORMAT_RGBA8888,
		SDL_TEXTUREACCESS_TARGET,
		EDITOR_GAME_WIDTH,
		EDITOR_GAME_HEIGHT);
	SDL_SetTextureBlendMode(game_texture, SDL_BLENDMODE_BLEND);
	editor_set_game_texture(game_texture);
	#endif

	player_texture = r_load_texture("assets/player.png");

	/* setup the player */
	{
		transform t;
		srender s;
		collider c;
		status st;
		player = create_entity();
		t = transform_add(player);
		s = srender_add(player);
		c = collider_add(player);
		intent_add(player);
		actuator_add(player);
		st = status_add(player);
		transform_set_position(t, (vec2){0, 0});
		transform_set_scale(t, (vec2){1, 1});
		transform_set_rotation(t, 90.0f);
		srender_set_sprite(s, player_texture);
		/* srender_set_color(s, (vec3){0, 255, 0}); */
		collider_set_velocity(c, (vec2){0, 0});
		status_set_speed(st, 10.0f);
	}

	/* setup the camera */
	{
		transform t;
		camera = create_entity();
		t = transform_add(camera);
		transform_set_position(t, (vec2){0, 0});
	}

	game_input = (InputProfileStruct){0};
	float current_time, previous_time, fixed_dt = 1.0f / 60.0f;
	float tick = 0.0f; //time passed since last fixed update
	current_time = SDL_GetTicks() / 1000.0f;
	previous_time = current_time;
	while (!quit) {
		current_time = SDL_GetTicks() / 1000.0f;
		float delta_time = current_time-previous_time;
		previous_time = current_time;
		if (delta_time > 0.1f) delta_time = 0.1f;

		/* event polling */
		SDL_Event e;
		#ifndef NO_EDITOR
		editor_begin_poll();
		#endif
		game_input.previous = game_input.current;
		while (SDL_PollEvent(&e)) {
			switch (e.type) {
			case SDL_QUIT:
				quit = true;
				break;
			case SDL_WINDOWEVENT:
				switch (e.window.event) {
				case SDL_WINDOWEVENT_CLOSE:
					quit = true;
					break;
				}
				r_handle_event(&e);
				break;
			default:
				break;
			}

#ifndef NO_EDITOR
			editor_handle_event(&e);
			if (game_focused) {
				input_mappers[0].update(
					&e, &game_input.current);
			}
#else
			input_mappers[0].update(
				&e, &game_input.current);
#endif
		}
		#ifndef NO_EDITOR
		editor_end_poll();
		#endif

		/* mouse aiming */
		{
			int mouse_x, mouse_y;
			vec2 mouse_game;
			bool have_mouse;

			SDL_GetMouseState(&mouse_x, &mouse_y);

			#ifndef NO_EDITOR
			have_mouse = editor_mouse_to_game(&mouse_game);
			#else
			have_mouse = r_screen_to_game(
				mouse_x, mouse_y, &mouse_game);
			#endif

			if (have_mouse) {
				transform p_t = transform_get(player);
				transform c_t = transform_get(camera);

				vec2 p_pos = transform_position(p_t);
				vec2 c_pos = transform_position(c_t);

				vec2 mouse_world = {
					c_pos.x + mouse_game.x -
					GAME_VIEW_WIDTH * 0.5f,
					c_pos.y - mouse_game.y +
					GAME_VIEW_HEIGHT * 0.5f
				};

				float dx = mouse_world.x - p_pos.x;
				float dy = mouse_world.y - p_pos.y;

				if (dx * dx + dy * dy > 0.0001f) {
					float angle = atan2f(dy, dx) *
						(180.0f / PI);

					transform_set_rotation(p_t, angle);
				}
			}
		}

		/* update player input */
		{
			intent i = intent_get(player);
			intent_set_movement(
				i,
				(vec2){game_input.current.movement.x,
				game_input.current.movement.y});
		}
		actuator_update();
		
		/* fixed update */
		tick += delta_time;
		while (tick >= fixed_dt) {
			tick -= fixed_dt;

			ph_update(fixed_dt, 5);
			collider_sync_physics();

			/* update the camera */
			{
				transform c_t = transform_get(camera);
				transform p_t = transform_get(player);

				vec2 p_pos = transform_position(p_t);
				vec2 c_pos = transform_position(c_t);

				vec2 to_player = (vec2){
					p_pos.x - c_pos.x,
					p_pos.y - c_pos.y
				};
				float distance = vec2_length(to_player);

				if (distance >= CAM_DEAD_ZONE) {
					vec2 dir = vec2_normal(to_player);
					float excess = distance - CAM_DEAD_ZONE;
					float smoothing = 8.0f;
					float amount = excess *
						smoothing * fixed_dt;
					if (amount > excess)
						amount = excess;
					c_pos.x += dir.x * amount;
					c_pos.y += dir.y * amount;
					transform_set_position(
						c_t, c_pos);
				}
			}
		}

		flush_entities();
		flush_all_components();

		/* rendering */
		#ifndef NO_EDITOR
		SDL_SetRenderTarget(game_renderer, game_texture);
		#endif

		r_set_draw_color(0, 0, 0, 0);
		r_clear();

		r_set_draw_color(40, 40, 40, 255);
		r_set_viewport((viewport_t){0, 0, 1, 1, 1});
		r_fill_rect(&(SDL_FRect){0, 0, ASPECT_RATIO, 1});

		r_set_viewport((viewport_t){0, 0, 1, 1,
				GAME_VIEW_HEIGHT});
		{
			SDL_FRect coords;
			transform t = transform_get(camera);
			vec2 cam_pos = transform_position(t);

			/* rendering the parallax */
			r_set_draw_color(105, 52, 98, 255);
			float integral = 0.0f;
			for (int pos_y = -1; pos_y < GAME_VIEW_HEIGHT+1;
			     pos_y++) {
				coords.x = 0.0f;
				coords.y = pos_y + modff(cam_pos.y,
							 &integral);
				coords.w = GAME_VIEW_WIDTH;
				coords.h = 0.05f;
				r_fill_rect(&coords);
			}

			for (int pos_x = -1; pos_x < GAME_VIEW_WIDTH+1;
			     pos_x++) {
				coords.x = pos_x - modff(cam_pos.x,
							 &integral);
				coords.y = 0.0f;
				coords.w = 0.05f;
				coords.h = GAME_VIEW_HEIGHT;
				r_fill_rect(&coords);
			}

			/* rendering the sprites */
			srender_draw_all(cam_pos);

			/* rendering the health bars */
			status_draw(cam_pos);
		}

#ifndef NO_EDITOR /* the editor */
		SDL_SetRenderTarget(game_renderer, NULL);
		{
			int width, height;
			SDL_Rect coords;
			SDL_GetWindowSize(game_window, &width, &height);
			coords.x = 0;
			coords.y = 0;
			coords.w = width;
			coords.h = height;
			SDL_RenderSetViewport(game_renderer, &coords);
		}

		if (editor_begin("Game",
				 &(SDL_Rect){300, 50, 900, 600})) {
			game_focused = editor_window_has_focus();
			editor_render_game();
		} editor_end();
		
		inspector_inspect(player);
		if (editor_begin("Bench", &(SDL_Rect){30, 280,
					250, 250})) {
			char buf[32];
			editor_layout_row_dynamic(0, 1);
			snprintf(buf, sizeof(buf), "frame time: %f",
				 delta_time);
			editor_label(buf, ED_ALIGN_CENTER);
		} editor_end();
		editor_render();
#endif /* NO_EDITOR */

		r_present();
	}

	return 0;
}
