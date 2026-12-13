export module gravity:shape;

import :common;
import :constants;
import :mesh;

namespace gravity::shape
{
	export auto build(std::array<mesh_t, GRAVITY::APP_MESH_COUNT>& meshes) -> bool
	{
		float pi2 = static_cast<float>(ALLEGRO::PI) * 2.0f;

		std::array<float, GRAVITY::APP_MESH_COUNT> angles
		{
			pi2 / 8.0f,
			pi2 / 4.0f,
			0.0f,
			pi2 / 4.0f,
			pi2 / 4.0f,
			pi2 / 4.0f
		};

		for (size_t i = 0; i < meshes.size(); ++i)
		{
			float radius = 1.25f;
			size_t outer_points = 4 + i;
			std::vector<ALLEGRO::VERTEX> vertices
			{
				{ 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, { 1.0f, 1.0f, 1.0f, 1.0f } } // Center vertex
			};

			if (i == 0)
			{
				radius *= std::sqrt(2.0f);
			}

			float angle = 0;
			float angle_increment = 2.0f * static_cast<float>(ALLEGRO::PI) / static_cast<float>(outer_points);

			for (size_t j = 0; j < outer_points; ++j)
			{
				float rotated_angle = angle + angles[outer_points - 4];

				float x = radius * std::cos(rotated_angle);
				float y = radius * std::sin(rotated_angle);
				float uv_x = x;
				float uv_y = y;
				vertices.push_back({ x, y, 0.0f, uv_x, uv_y,{ 1.0f, 1.0f, 1.0f, 1.0f } });

				angle += angle_increment;
			}

			float max_x = -std::numeric_limits<float>::infinity();
			float min_x = std::numeric_limits<float>::infinity();
			float max_y = -std::numeric_limits<float>::infinity();
			float min_y = std::numeric_limits<float>::infinity();

			for (const auto& vertex : vertices)
			{
				if (vertex.x > max_x) max_x = vertex.x;
				if (vertex.x < min_x) min_x = vertex.x;
				if (vertex.y > max_y) max_y = vertex.y;
				if (vertex.y < min_y) min_y = vertex.y;
			}

			float width = max_x - min_x;
			float height = max_y - min_y;

			for (auto& vertex : vertices)
			{
				float uv_x = (vertex.x - min_x) / width;
				float uv_y = (vertex.y - min_y) / height;
				vertex.u = uv_x;
				vertex.v = uv_y;
			}

			std::vector<int32_t> indices;
			for (size_t j = 1; j <= outer_points; ++j)
			{
				indices.push_back(0); // Center vertex
				indices.push_back(static_cast<int32_t>(j));
				indices.push_back(static_cast<int32_t>((j % outer_points) + 1));
			}

			std::span<ALLEGRO::VERTEX> vertex_span(vertices.data(), vertices.size());
			std::span<int32_t> index_span(indices.data(), indices.size());

			if (!mesh::build(meshes[i], vertex_span, index_span))
			{
				return false;
			}
		}

		return true;
	}
}
