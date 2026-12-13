export module holidays:constants;

import :common;

namespace HOLIDAYS
{
	export constexpr std::uint32_t APP_FLAG_RUNNING{ 1 << 0 };
	export constexpr std::uint32_t APP_FLAG_UPDATE{ 1 << 1 };
    export constexpr std::uint32_t APP_FLAG_WINDOW_FULL_SCREEN{ 1 << 2 };
	export constexpr std::uint32_t APP_FLAG_SHADER_FULL_SCREEN{ 1 << 3 };

	export constexpr std::string_view APP_NAME{ "Holidays" };
	export constexpr std::int32_t APP_DISPLAY_WIDTH{ 1200 };
	export constexpr std::int32_t APP_DISPLAY_HEIGHT{ 800 };
	export constexpr std::int32_t APP_DISPLAY_FLAGS
    { 
        ALLEGRO::DISPLAY_FLAG_WINDOWED | 
        ALLEGRO::DISPLAY_FLAG_RESIZABLE	| 
        ALLEGRO::DISPLAY_FLAG_OPENGL | 
        ALLEGRO::DISPLAY_FLAG_PROGRAMMABLE_PIPELINE
    };

	export constexpr std::size_t APP_MESH_COUNT{ 6 };
	export constexpr std::size_t APP_ROTATION_STEPS{ 64 };
	export constexpr float APP_ROTATION_STEP{ 2.0f * static_cast<float>(ALLEGRO::PI) / static_cast<float>(APP_MESH_COUNT) / static_cast<float>(APP_ROTATION_STEPS) };

	export constexpr std::uint32_t KEY_DEFAULT{ 0 };
	export constexpr std::uint32_t KEY_CHANGED{ 1 << 0 };
	export constexpr std::uint32_t KEY_PRESSED{ 1 << 1 };
	export constexpr std::int32_t BITMAP_SIZE{ 512 };

    export enum class SHADER_TYPE : std::uint32_t
	{
		FIREPLACE,
        SLEIGH_RIDE,
        SNOW_FLAKE,
        SNOW_GLOBE,
		SNOWY_TREE,
        SNOW_FLAKE_BLIZZARD
	};

	export const size_t BITMAP_SHADER_COUNT{ 6 };

	export const std::array<std::string_view, BITMAP_SHADER_COUNT> SHADER_NAMES
	{
		"fireplace",
		"sleigh_ride",
		"snow_flake",
		"snow_globe",
		"snowy_tree",
		"snow_flake_blizzard"
	};

	export const std::array<std::string_view, BITMAP_SHADER_COUNT> SHADER_TITLES
    {
        "Cozy Fireplace",
        "Santa's Sleigh Ride",
        "Snow Flake",
        "Snow Globe",
        "Snowy Tree",
        "Snow Flake Blizzard"
    };

    // Define inline GLSL vertex shader
    export const std::string MAIN_VERTEX_SHADER_SOURCE
    {
        R"(#version 330 core

            in vec4 al_pos;
            in vec4 al_color;
            in vec2 al_texcoord;
            uniform mat4 al_projview_matrix;
            out vec4 varying_color;
            out vec2 varying_texcoord;
            void main()
            {
               varying_color = al_color;
               varying_texcoord = al_texcoord;
               gl_Position = al_projview_matrix * al_pos;
            })"
    };

    // Define inline GLSL fragment shader
    export const std::string MAIN_FRAGMENT_SHADER_SOURCE
    {
        R"(#version 330 core

            out vec4 gl_FragColor;
            uniform sampler2D al_tex;
            uniform vec3 tint;
            in vec4 varying_color;
            in vec2 varying_texcoord;
            void main()
            {
               vec4 tmp = texture2D(al_tex, varying_texcoord);
               gl_FragColor = tmp;})"
    };

    // Define inline GLSL vertex shader
    export const std::string BITMAP_VERTEX_SHADER_SOURCE
    {
        R"(#version 330 core

            in vec4 al_pos;
            uniform mat4 al_projview_matrix;
            out vec4 gl_Position;

            void main()
            {
               gl_Position = al_projview_matrix * al_pos;
            })"
    };

    // Define inline GLSL fragment shader
    export const std::string BITMAP_FRAGMENT_SHADER_SOURCE_START
    {
        R"(#version 330 core

            out vec4 gl_FragColor;
            uniform vec2 u_position;
            uniform vec2 u_world;
            uniform vec2 u_resolution;
            uniform vec2 u_mouse;
            uniform float u_time;)"
    };

	export const std::string BITMAP_FRAGMENT_SHADER_SOURCE_END
	{
		R"(void main()
            {
	            vec2 fragCoord = (gl_FragCoord.xy - u_position);
	            fragCoord.y = u_resolution.y - (u_world.y - fragCoord.y);
	            mainImage(gl_FragColor, fragCoord);
            })"
	};
}
