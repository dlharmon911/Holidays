export module holidays:shader;

import :common;
import :constants;

namespace holidays
{
	export using shader_t = ALLEGRO::SHADER;

	namespace shader
	{
		export auto build(shader_t& shader, const std::string& vertex_shader, const std::string& fragment_shader) -> bool
		{
			shader = al::create_shader(ALLEGRO::SHADER_GLSL);

			if (!shader)
			{
				return false;
			}

			if (!al::attach_shader_source(shader, ALLEGRO::VERTEX_SHADER, vertex_shader.data()))
			{
				return false;
			}

			if (!al::attach_shader_source(shader, ALLEGRO::PIXEL_SHADER, fragment_shader.data()))
			{
				return false;
			}

			if (!al::build_shader(shader))
			{
				return false;
			}

			return true;
		}

		export auto load(shader_t& shader, const std::string& vertex_filename, const std::string& fragment_filename) -> bool
		{
			shader = al::create_shader(ALLEGRO::SHADER_GLSL);
			
			if (!shader)
			{
				return false;
			}
			
			if (!al::attach_shader_source_file(shader, ALLEGRO::VERTEX_SHADER, vertex_filename.data()))
			{
				return false;
			}

			if (!al::attach_shader_source_file(shader, ALLEGRO::PIXEL_SHADER, fragment_filename.data()))
			{
				return false;
			}
			
			if (!al::build_shader(shader))
			{
				return false;
			}

			return true;
		}

		namespace bitmap
		{
			static auto load_text(std::string& text, const std::string& filename) -> bool
			{
				if (!al::filename_exists(filename.c_str()))
				{
					return false;
				}

				ALLEGRO::FILE file = al::fopen(filename.c_str(), "rb");
				if (!file)
				{
					return false;
				}

				size_t file_size = al::fsize(file);
				if (0 == file_size)
				{
					return false;
				}

				text.resize(file_size);
				for (size_t i = 0; i < file_size; ++i)
				{
					text[i] = static_cast<char>(al::fgetc(file));
				}

				return true;
			}

			export auto load(std::array<shader_t, HOLIDAYS::BITMAP_SHADER_COUNT>& shaders) -> bool
			{
				for (std::size_t i = 0; i < HOLIDAYS::BITMAP_SHADER_COUNT; ++i)
				{
					const std::string& filename = std::string("assets/shaders/") + std::string(HOLIDAYS::SHADER_NAMES[i]) + std::string(".txt");
					std::string fragment_text;
					std::string mid;
					std::string vertex_text = HOLIDAYS::BITMAP_VERTEX_SHADER_SOURCE;

					if (!load_text(mid, filename))
					{
						return false;
					}

					fragment_text += HOLIDAYS::BITMAP_FRAGMENT_SHADER_SOURCE_START + mid + HOLIDAYS::BITMAP_FRAGMENT_SHADER_SOURCE_END;
					
					if (!shader::build(shaders[i], vertex_text, fragment_text))
					{
						return false;
					}
				}

				return true;
			}
		}
	}
}
