export module holidays:app;

import :common;
import :constants;
import :shader;
import :mesh;
import :shape;

namespace holidays
{
	struct vec4_t
	{
		float x;
		float y;
		float z;
		float w;
	};

	struct vec2_t
	{
		float x;
		float y;
	};

	export struct data_t
	{
		ALLEGRO::DISPLAY m_display{ nullptr };
		ALLEGRO::EVENT_QUEUE m_event_queue{ nullptr };
		ALLEGRO::TIMER m_timer{ nullptr };
		shader_t m_shader{ nullptr };
		std::array<shader_t, HOLIDAYS::BITMAP_SHADER_COUNT> m_bitmap_shaders;
		std::array<mesh_t, HOLIDAYS::APP_MESH_COUNT> m_meshes;
		std::uint32_t m_flags{ HOLIDAYS::APP_FLAG_RUNNING | HOLIDAYS::APP_FLAG_UPDATE };
		float m_angle{ 0.0f };
		std::int32_t m_shader_index{ 0 };
		std::int32_t m_steps{ 0 };
		std::array<std::int32_t, ALLEGRO::KEY_MAX> m_key_states{ 0 };
		ALLEGRO::BITMAP m_bitmap{ nullptr };
		ALLEGRO::FONT m_font{ nullptr };
		float m_time{ 0.0f };
	};

	export auto shutdown(data_t& data) -> void
	{
		if (data.m_font)
		{
			data.m_font.reset();
		}

		for (auto& shader : data.m_bitmap_shaders)
		{
			if (shader)
			{
				shader.reset();
			}
		}

		if (data.m_bitmap)
		{
			data.m_bitmap.reset();
		}

		for (auto& mesh : data.m_meshes)
		{
			mesh::clear(mesh);
		}

		if (data.m_shader)
		{
			data.m_shader.reset();
		}

		if (data.m_timer)
		{
			data.m_timer.reset();
		}

		if (data.m_event_queue)
		{
			data.m_event_queue.reset();
		}

		if (data.m_display)
		{
			data.m_display.reset();
		}

		if (al::ttf_addon::is_initialized())
		{
			al::ttf_addon::shutdown();
		}

		if (al::primitives_addon::is_initialized())
		{
			al::primitives_addon::shutdown();
		}

		if (al::image_addon::is_initialized())
		{
			al::image_addon::shutdown();
		}

		if (al::font_addon::is_initialized())
		{
			al::font_addon::shutdown();
		}

		if (al::audio_addon::is_installed())
		{
			al::audio_addon::shutdown();
		}

		if (al::is_mouse_installed())
		{
			al::uninstall_mouse();
		}

		if (al::is_keyboard_installed())
		{
			al::uninstall_keyboard();
		}

		if (al::is_system_installed())
		{
			al::uninstall_system();
		}
	}

	export auto init(data_t& data) -> bool
	{
		if (!al::init())
		{
			return false;
		}

		if (!al::install_keyboard())
		{
			return false;
		}

		if (!al::install_mouse())
		{
			return false;
		}

		if (!al::audio_addon::install())
		{
			return false;
		}

		if (!al::acodec_addon::init())
		{
			return false;
		}

		if (!al::image_addon::init())
		{
			return false;
		}

		if (!al::primitives_addon::init())
		{
			return false;
		}

		if (!al::font_addon::init())
		{
			return false;
		}

		if (!al::ttf_addon::init())
		{
			return false;
		}

		al::set_new_bitmap_flags(ALLEGRO::BITMAP_FLAG_MIN_LINEAR | ALLEGRO::BITMAP_FLAG_MAG_LINEAR | ALLEGRO::BITMAP_FLAG_MIPMAP);
		al::set_new_display_option(ALLEGRO::DISPLAY_OPTION_SAMPLE_BUFFERS, 1, ALLEGRO::DISPLAY_OPTION_IMPORTANCE_SUGGEST);
		al::set_new_display_option(ALLEGRO::DISPLAY_OPTION_SAMPLES, 4, ALLEGRO::DISPLAY_OPTION_IMPORTANCE_SUGGEST);
		al::set_new_display_option(ALLEGRO::DISPLAY_OPTION_DEPTH_SIZE, 16, ALLEGRO::DISPLAY_OPTION_IMPORTANCE_SUGGEST);
		al::set_new_display_flags(HOLIDAYS::APP_DISPLAY_FLAGS);
		al::set_new_window_title(HOLIDAYS::APP_NAME.data());
		data.m_display = al::create_display(HOLIDAYS::APP_DISPLAY_WIDTH, HOLIDAYS::APP_DISPLAY_HEIGHT);
		if (!data.m_display)
		{
			return false;
		}

		data.m_event_queue = al::create_event_queue();
		if (!data.m_event_queue)
		{
			return false;
		}

		std::int32_t refresh_rate = al::get_display_refresh_rate(data.m_display);

		data.m_timer = al::create_timer(1.0 / static_cast<double>(refresh_rate));
		if (!data.m_timer)
		{
			return false;
		}

		al::register_event_source(data.m_event_queue, al::get_display_event_source(data.m_display));
		al::register_event_source(data.m_event_queue, al::get_timer_event_source(data.m_timer));
		al::register_event_source(data.m_event_queue, al::get_keyboard_event_source());
		al::register_event_source(data.m_event_queue, al::get_mouse_event_source());

		if (!shader::build(data.m_shader, HOLIDAYS::MAIN_VERTEX_SHADER_SOURCE, HOLIDAYS::MAIN_FRAGMENT_SHADER_SOURCE))
		{
			return false;
		}

		if (!shape::build(data.m_meshes))
		{
			return false;
		}

		data.m_bitmap = al::create_bitmap(HOLIDAYS::BITMAP_SIZE, HOLIDAYS::BITMAP_SIZE);
		if (!data.m_bitmap)
		{
			return false;
		}

		if (!shader::bitmap::load(data.m_bitmap_shaders))
		{
			return false;
		}

		ALLEGRO::BITMAP target_bitmap = al::get_target_bitmap();
		al::set_target_bitmap(data.m_bitmap);
		al::clear_to_color(al::map_rgb(0, 0, 0));
		al::set_target_bitmap(target_bitmap);

		data.m_font = al::create_builtin_font();
		if (!data.m_font)
		{
			return false;
		}

		data.m_key_states.fill(HOLIDAYS::KEY_DEFAULT);

		return true;
	}

	static auto input(data_t& data) -> void
	{
		ALLEGRO::EVENT event;

		while (!al::is_event_queue_empty(data.m_event_queue))
		{
			al::get_next_event(data.m_event_queue, event);

			switch (event.type)
			{
			case ALLEGRO::EVENT_TYPE_DISPLAY_CLOSE:
			{
				data.m_flags &= ~HOLIDAYS::APP_FLAG_RUNNING;
			} break;
			case ALLEGRO::EVENT_TYPE_DISPLAY_RESIZE:
			{
				data.m_flags |= HOLIDAYS::APP_FLAG_UPDATE;
				al::acknowledge_resize(data.m_display);
			} break;
			case ALLEGRO::EVENT_TYPE_TIMER:
			{
				data.m_flags |= HOLIDAYS::APP_FLAG_UPDATE;

				std::int32_t refresh_rate = al::get_display_refresh_rate(data.m_display);
				data.m_time += static_cast<float>(1.0 / static_cast<double>(refresh_rate));
			} break;
			case ALLEGRO::EVENT_TYPE_KEY_DOWN:
			{
				data.m_key_states[event.keyboard.keycode] = HOLIDAYS::KEY_PRESSED | HOLIDAYS::KEY_CHANGED;
			} break;
			case ALLEGRO::EVENT_TYPE_KEY_UP:
			{
				data.m_key_states[event.keyboard.keycode] = HOLIDAYS::KEY_CHANGED;
			} break;
			default:
				break;
			}
		}
	}

	static auto update(data_t& data) -> void
	{
		if ((data.m_key_states[ALLEGRO::KEY_F11] & HOLIDAYS::KEY_PRESSED) &&
			(data.m_key_states[ALLEGRO::KEY_F11] & HOLIDAYS::KEY_CHANGED))
		{
			data.m_key_states[ALLEGRO::KEY_F11] = HOLIDAYS::KEY_PRESSED;
			data.m_flags ^= HOLIDAYS::APP_FLAG_WINDOW_FULL_SCREEN;

			bool is_fullscreen = (data.m_flags & HOLIDAYS::APP_FLAG_WINDOW_FULL_SCREEN) != 0;
			al::set_display_flag(data.m_display, ALLEGRO::DISPLAY_FLAG_FULLSCREEN_WINDOW, is_fullscreen);
		}

		if ((data.m_key_states[ALLEGRO::KEY_ESCAPE] & HOLIDAYS::KEY_PRESSED) &&
			(data.m_key_states[ALLEGRO::KEY_ESCAPE] & HOLIDAYS::KEY_CHANGED))
		{
			data.m_flags &= ~HOLIDAYS::APP_FLAG_RUNNING;
			return;
		}

		if (0 == data.m_steps)
		{
			if ((data.m_key_states[ALLEGRO::KEY_F2] & HOLIDAYS::KEY_PRESSED) &&
				(data.m_key_states[ALLEGRO::KEY_F2] & HOLIDAYS::KEY_CHANGED))
			{
				data.m_key_states[ALLEGRO::KEY_F2] = HOLIDAYS::KEY_PRESSED;
				data.m_flags ^= HOLIDAYS::APP_FLAG_SHADER_FULL_SCREEN;
			}

			if (!(data.m_flags & HOLIDAYS::APP_FLAG_SHADER_FULL_SCREEN))
			{
				if ((data.m_key_states[ALLEGRO::KEY_LEFT] & HOLIDAYS::KEY_PRESSED) &&
					(data.m_key_states[ALLEGRO::KEY_LEFT] & HOLIDAYS::KEY_CHANGED))
				{
					data.m_key_states[ALLEGRO::KEY_LEFT] = HOLIDAYS::KEY_PRESSED;
					data.m_steps = static_cast<std::int32_t>(HOLIDAYS::APP_ROTATION_STEPS);
					--data.m_shader_index;
					if (data.m_shader_index < 0)
					{
						data.m_shader_index = HOLIDAYS::BITMAP_SHADER_COUNT - 1;
					}
				}

				if ((data.m_key_states[ALLEGRO::KEY_RIGHT] & HOLIDAYS::KEY_PRESSED) &&
					(data.m_key_states[ALLEGRO::KEY_RIGHT] & HOLIDAYS::KEY_CHANGED))
				{
					data.m_key_states[ALLEGRO::KEY_RIGHT] = HOLIDAYS::KEY_PRESSED;
					data.m_steps = -static_cast<std::int32_t>(HOLIDAYS::APP_ROTATION_STEPS);
					++data.m_shader_index;
					if (data.m_shader_index >= HOLIDAYS::BITMAP_SHADER_COUNT)
					{
						data.m_shader_index = 0;
					}
				}
			}
		}
		else
		{
			bool right = data.m_steps > 0;
			data.m_angle += HOLIDAYS::APP_ROTATION_STEP * (right ? 1.0f : -1.0f);
			data.m_steps += (right ? -1 : 1);
		}

	}

	static auto render_bitmap(data_t& data, std::int32_t i) -> void
	{
		ALLEGRO::SHADER& shader = data.m_bitmap_shaders[i];
		ALLEGRO::BITMAP target_bitmap = al::get_target_bitmap();
		std::int32_t width = al::get_bitmap_width(target_bitmap);
		std::int32_t height = al::get_bitmap_height(target_bitmap);
		vec2_t u_position{ 0.0f, 0.0f };
		vec2_t u_world{ static_cast<float>(width), static_cast<float>(height) };
		vec2_t u_resolution{ static_cast<float>(width), static_cast<float>(height) };

		al::use_shader(shader);
		al::set_shader_float_vector("u_position", 2, &u_position.x, 1);
		al::set_shader_float_vector("u_world", 2, &u_world.x, 1);
		al::set_shader_float_vector("u_resolution", 2, &u_resolution.x, 1);
		al::set_shader_float_vector("u_time", 1, &data.m_time, 1);
		al::draw_filled_rectangle(0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height), al::map_rgb(0, 0, 0));
		al::use_shader();
	}

	static auto render_fullscreen(data_t& data) -> void
	{
		ALLEGRO::BITMAP target_bitmap = al::get_target_bitmap();
		al::set_target_bitmap(data.m_bitmap);
		render_bitmap(data, data.m_shader_index);
		al::set_target_bitmap(target_bitmap);
		al::draw_scaled_bitmap(data.m_bitmap, 0, 0, HOLIDAYS::BITMAP_SIZE, HOLIDAYS::BITMAP_SIZE,
			0, 0, al::get_bitmap_width(target_bitmap), al::get_bitmap_height(target_bitmap), 0);
	}

	static auto render_normal(data_t& data) -> void
	{
		ALLEGRO::TRANSFORM projection;
		ALLEGRO::TRANSFORM model;
		ALLEGRO::TRANSFORM camera;
		ALLEGRO::TRANSFORM modelview;
		ALLEGRO::TRANSFORM mesh_transform;
		ALLEGRO::STATE state;
		ALLEGRO::BITMAP target_bitmap = al::get_target_bitmap();

		al::store_state(state, ALLEGRO::STATE_FLAG_ALL);
		al::clear_depth_buffer(1.0f);

		// Set up projection matrix		
		al::identity_transform(projection);
		float display_width = static_cast<float>(al::get_bitmap_width(target_bitmap));
		float display_height = static_cast<float>(al::get_bitmap_height(target_bitmap));
		float aspect_ratio = display_height / display_width;
		al::perspective_transform(projection, -1, -aspect_ratio, 1, 1, aspect_ratio, 1000);
		al::use_projection_transform(projection);

		ALLEGRO::BITMAP icon_bitmap = al::load_bitmap("assets/images/icon.png");
		if (icon_bitmap)
		{
			al::convert_mask_to_alpha(icon_bitmap, al::map_rgb(0xff, 0x00, 0xff));
			al::set_display_icon(data.m_display, icon_bitmap);
			icon_bitmap.reset();
		}

		// Set up modelview matrix
		al::identity_transform(model);
		al::translate_transform_3d(model, 0.0f, 0.0f, -0.5f);

		al::build_camera_transform(camera,
			0.0f, 0.0f, 0.0f,
			0.0f, 0.0f, 3.0f,
			0.0f, 1.0f, 0.0f // Up
		);

		al::identity_transform(modelview);
		al::compose_transform(modelview, model);
		al::compose_transform(modelview, camera);

		for (size_t i = 0; i < data.m_meshes.size(); ++i)
		{
			al::set_target_bitmap(data.m_bitmap);
			render_bitmap(data, static_cast<std::int32_t>(i));
			al::set_target_bitmap(target_bitmap);

			al::use_shader(data.m_shader);

			const auto& mesh = data.m_meshes[i];
			float arc = 2.0f * static_cast<float>(ALLEGRO::PI) / data.m_meshes.size();

			al::identity_transform(mesh_transform);
			al::translate_transform_3d(mesh_transform, 0.0f, 0.0f, 2.5f);
			al::rotate_transform_3d(mesh_transform, 0.0f, 1.0f, 0.0f, data.m_angle + static_cast<float>(i) * arc);
			al::scale_transform_3d(mesh_transform, -1.0f, -1.0f, 1.0f);
			al::compose_transform(mesh_transform, modelview);
			al::use_transform(mesh_transform);

			al::set_render_state(ALLEGRO::RENDER_STATE_DEPTH_TEST, 1);
			mesh::draw(mesh, data.m_bitmap);
			al::set_render_state(ALLEGRO::RENDER_STATE_DEPTH_TEST, 0);
		}

		al::use_shader();
		al::restore_state(state);
	}

	static auto render(data_t& data) -> void
	{
		al::clear_to_color(al::map_rgb(0x16, 0x16, 0x21));

		if (data.m_flags & HOLIDAYS::APP_FLAG_SHADER_FULL_SCREEN)
		{
			render_fullscreen(data);
		}
		else
		{
			render_normal(data);
		}

		int32_t display_width = al::get_bitmap_width(al::get_target_bitmap());
		int32_t display_height = al::get_bitmap_height(al::get_target_bitmap());
		int32_t font_height = al::get_font_line_height(data.m_font);
		int32_t font_width = al::get_text_width(data.m_font, HOLIDAYS::SHADER_TITLES[data.m_shader_index].data());
		ALLEGRO::TRANSFORM current_transform;
		ALLEGRO::TRANSFORM transform;
		float scale{ 3.0f };
		float x{ static_cast<float>(display_width) - 16.0f };
		float y{ static_cast<float>(display_height - font_height)  - 16.0f  };

		al::copy_transform(current_transform, al::get_current_transform());
		al::identity_transform(transform);
		al::scale_transform(transform, scale, scale);
		al::compose_transform(transform, current_transform);
		al::translate_transform(transform, x, y);
		al::use_transform(transform);
	
		al::draw_text(data.m_font, al::map_rgb(0xff, 0xff, 0xff), 0.0f, 0.0f, ALLEGRO::FLAG_ALIGN_RIGHT, HOLIDAYS::SHADER_TITLES[data.m_shader_index].data());
		al::use_transform(current_transform);

		al::flip_display();
	}

	static auto loop(data_t& data) -> void
	{
		al::start_timer(data.m_timer);

		while (data.m_flags & HOLIDAYS::APP_FLAG_RUNNING)
		{
			input(data);

			if (data.m_flags & HOLIDAYS::APP_FLAG_UPDATE)
			{
				update(data);
				data.m_flags &= ~HOLIDAYS::APP_FLAG_UPDATE;
			}

			render(data);

			al::rest(0.01);
		}

		al::stop_timer(data.m_timer);
	}

	export auto run(const std::span<std::string_view> args) -> std::int32_t
	{
		data_t data;
		
		if (init(data))
		{
			loop(data);
		}
	
		shutdown(data);
		
		return 0;
	}
}
