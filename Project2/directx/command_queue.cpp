#include "command_queue.h"
#include <cassert>

CommandQueue::~CommandQueue() {
    // コマンドキューの解放
    if (_commandQueue) {
        _commandQueue->Release();
        _commandQueue = nullptr;
    }
}

[[nodiscard]] bool CommandQueue::create(const Device& device) noexcept {
    D3D12_COMMAND_QUEUE_DESC desc{};
    desc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;      
    desc.Priority = D3D12_COMMAND_QUEUE_PRIORITY_NORMAL;  
    desc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;       
    desc.NodeMask = 0;                                    

    // コマンドキューの作成
    const auto hr = device.get()->CreateCommandQueue(&desc, IID_PPV_ARGS(&_commandQueue));
    if (FAILED(hr)) {
        assert(false && "コマンドキューの作成に失敗");
        return false;
    }
    return true;
}

[[nodiscard]] ID3D12CommandQueue* CommandQueue::get() const noexcept {
    if (!_commandQueue) {
        assert(false && "コマンドキューが未作成です");
    }
    return _commandQueue;
}
