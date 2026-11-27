#include "command_allocator.h"
#include <cassert>

CommandAllocator::~CommandAllocator() {
	if (_commandAllocator) {
		_commandAllocator->Release();
		_commandAllocator = nullptr;
	}
}

[[nodiscard]] bool CommandAllocator::create(const Device& device, const D3D12_COMMAND_LIST_TYPE type)noexcept {
	_type = type;

	const auto hr = device.get()->CreateCommandAllocator(_type, IID_PPV_ARGS(&_commandAllocator));
	if (FAILED(hr)) {
		assert(false && "コマンドアロケーターの作成に失敗しました");
		return false;
	}
	return true;
}

void CommandAllocator::reset()noexcept {
	if (!_commandAllocator) {
		assert(false && "コマンドアロケーターが未作成です");
	}

	_commandAllocator->Reset();
}

[[nodiscard]] ID3D12CommandAllocator* CommandAllocator::get()const noexcept {
	if (!_commandAllocator) {
		assert(false && "コマンドアロケーターが未作成です");
	}

	return _commandAllocator;
}

[[nodiscard]] D3D12_COMMAND_LIST_TYPE CommandAllocator::getType() const noexcept {
	if (!_commandAllocator) {
		assert(false && "コマンドアロケーターが未設定です");
	}

	return _type;
}

