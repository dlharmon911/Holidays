export module holidays:mesh;

import :common;

namespace holidays
{
	struct mesh_t
	{
		ALLEGRO::VERTEX_BUFFER m_vertices;
		ALLEGRO::INDEX_BUFFER m_indices;
		std::int32_t m_vertex_count;
		std::int32_t m_index_count;
	};

	namespace mesh
	{
		static auto _build(mesh_t& mesh, const std::span<const ALLEGRO::VERTEX>& vertices, const std::span<const std::int32_t>& indices) -> bool
		{
			const ALLEGRO::VERTEX_DECL vertex_decl{ nullptr };

			if (0 == vertices.size() || 0 == indices.size())
			{
				return false;
			}

			mesh.m_vertices = al::create_vertex_buffer(vertex_decl, vertices.data(), vertices.size(), ALLEGRO::PRIM_BUFFER_DYNAMIC);
			if (!mesh.m_vertices)
			{
				return false;
			}

			mesh.m_indices = al::create_index_buffer(sizeof(std::int32_t), indices.data(), indices.size(), ALLEGRO::PRIM_BUFFER_DYNAMIC);
			if (!mesh.m_indices)
			{
				return false;
			}

			mesh.m_index_count = static_cast<std::int32_t>(indices.size());
			mesh.m_vertex_count = static_cast<std::int32_t>(vertices.size());

			return true;
		}

		export auto clear(mesh_t& mesh) -> void
		{
			if (mesh.m_vertices)
			{
				mesh.m_vertices.reset();
			}

			if (mesh.m_indices)
			{
				mesh.m_indices.reset();
			}

			mesh.m_index_count = 0;
			mesh.m_vertex_count = 0;
		}

		export auto build(mesh_t& mesh, const std::span<const ALLEGRO::VERTEX> vertices, const std::span<const std::int32_t> indices) -> bool
		{
			if (!_build(mesh, vertices, indices))
			{
				clear(mesh);
				return false;
			}

			return true;
		}

		export auto draw(const mesh_t& mesh, const ALLEGRO::BITMAP& bitmap = nullptr) -> void
		{
			if (!mesh.m_vertices || !mesh.m_indices)
			{
				return;
			}
				
			al::draw_indexed_buffer(mesh.m_vertices, bitmap, mesh.m_indices, 0, mesh.m_index_count, ALLEGRO::PRIM_TRIANGLE_LIST);
		}
	}
}
