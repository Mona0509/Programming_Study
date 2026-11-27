#pragma once
#include "../directx/device.h"
#include "../directx/command_list.h"

class TrianlePolygon final
{
public:
	TrianlePolygon() = default;
	~TrianlePolygon();

	[[nodiscard]] bool create(const Device& device)noexcept;
	[[nodiscard]] void draw(const CommandList& commandList)noexcept;

private:
	[[nodiscard]] bool createVertexBuffer(const Device& device)noexcept;

	[[nodiscard]] bool createIndexBuffer(const Device& device)noexcept;

private:
	ID3D12Resource* _vertexBuffer{};
	ID3D12Resource* _indexBuffer{};

	D3D12_VERTEX_BUFFER_VIEW _vertexBufferView = {};
	D3D12_INDEX_BUFFER_VIEW _indexBufferVies = {};
};

