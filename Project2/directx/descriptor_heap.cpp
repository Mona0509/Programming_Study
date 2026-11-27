#include "descriptor_heap.h"
#include <cassert>

DescriptorHeap::~DescriptorHeap() {
	if (_heap) {
		_heap->Release();
		_heap = nullptr;
	}
}

[[nodiscard]] bool DescriptorHeap::create(const Device& device, D3D12_DESCRIPTOR_HEAP_TYPE type, UINT numDescriptors, bool shaderVisibble) noexcept{
	D3D12_DESCRIPTOR_HEAP_DESC heapDesc = {};
	heapDesc.Type = type;
	heapDesc.NumDescriptors = numDescriptors;
	heapDesc.Flags = shaderVisibble ? D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE : D3D12_DESCRIPTOR_HEAP_FLAG_NONE;

	_type = type;

	HRESULT hr = device.get()->CreateDescriptorHeap(&heapDesc, IID_PPV_ARGS(&_heap));
	if (FAILED(hr)) {
		assert(false && "ディスクリプタヒープの生成に失敗しました");
		return false;
	}
	return true;
}

[[nodiscard]] ID3D12DescriptorHeap* DescriptorHeap::get()const noexcept {
	if (!_heap) {
		assert(false && "ディスクリプタヒープが未生成です");
	}
	return _heap;
}

[[nodiscard]] D3D12_DESCRIPTOR_HEAP_TYPE DescriptorHeap::getType()const noexcept {
	if (!_heap) {
		assert(false && "ディスクリプタヒープが未生成です");
	}
	return _type;
}
