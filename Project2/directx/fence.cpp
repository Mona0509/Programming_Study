#include "fence.h"
#include <cassert>

Fence::~Fence() {
	if (_fence) {
		_fence->Release();
		_fence = nullptr;
	}
}

[[nodiscard]] bool Fence::create(const Device& device)noexcept {
	HRESULT hr = device.get()->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&_fence));
	if (FAILED(hr)) {
		assert(false && "フェンスの作成に失敗しました");
		return false;
	}

	_waitGpuEvent = CreateEvent(nullptr, false, false, "WAIT_GPU");
	if (!_waitGpuEvent) {
		assert(false && "GPU同期用のイベントハンドルの作成に失敗しました");
		return false;
	}

	return true;
}

void Fence::wait(UINT64 fenceValue)const noexcept {
	if (!_fence) {
		assert(false && "フェンスが未作成です");
		return;
	}

	if (_fence->GetCompletedValue() < fenceValue) {
		_fence->SetEventOnCompletion(fenceValue, _waitGpuEvent);
		WaitForSingleObject(_waitGpuEvent, INFINITE);
	}
}

[[nodiscard]] ID3D12Fence* Fence::get()const noexcept {
	if (!_fence) {
		assert(false && "フェンスが未作成です");
	}
	
	return _fence;
}
