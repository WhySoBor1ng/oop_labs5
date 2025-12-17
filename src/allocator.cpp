#include "allocator.h"
#include <iostream>
#include <stdexcept>
#include <new>
#include <algorithm>
#include <iomanip>

DynamicBlockResource::DynamicBlockResource(size_t block_size)
    : m_block_size(block_size), m_main_block(nullptr), m_allocated_size(0)
{
    if (block_size == 0)
    {
        throw std::invalid_argument("Block size must be greater than 0");
    }
    m_main_block = ::operator new(block_size);
}

DynamicBlockResource::~DynamicBlockResource() noexcept
{
    if (m_main_block)
    {
        ::operator delete(m_main_block);
        m_main_block = nullptr;
    }
    m_blocks.clear();
}

void* DynamicBlockResource::do_allocate(size_t bytes, size_t alignment)
{
    if (bytes == 0)
    {
        throw std::invalid_argument("Invalid size of bytes");
    }

    if (alignment < alignof(std::max_align_t))
    {
        alignment = alignof(std::max_align_t);
    }

    if (m_allocated_size + bytes > m_block_size)
    {
        throw std::bad_alloc();
    }

    void* current_ptr = static_cast<char*>(m_main_block) + m_allocated_size;
    uintptr_t addr = reinterpret_cast<uintptr_t>(current_ptr);
    uintptr_t aligned_addr = (addr + alignment - 1) & ~(alignment - 1);
    size_t padding = aligned_addr - addr;

    if (m_allocated_size + bytes + padding > m_block_size)
    {
        throw std::bad_alloc();
    }

    void* ptr = reinterpret_cast<void*>(aligned_addr);
    m_allocated_size += bytes + padding;
    m_blocks.push_back({ptr, bytes});

    return ptr;
}

void DynamicBlockResource::do_deallocate(void* ptr, size_t bytes, size_t alignment) noexcept
{
    if (!ptr)
    {
        return;
    }

    auto it = std::find_if(m_blocks.begin(), m_blocks.end(),
        [ptr](const block_t& block) { return block.ptr == ptr; });

    if (it == m_blocks.end())
    {
        std::cerr << "Deallocate invalid pointer" << std::endl;
        return;
    }

    if (it->size != bytes)
    {
        std::cerr << "Size mismatch in deallocate. Expected: "
                  << it->size << ", Got: " << bytes << std::endl;
        return;
    }

    m_blocks.erase(it);
}

bool DynamicBlockResource::do_is_equal(const std::pmr::memory_resource& rhs) const noexcept
{
    return this == &rhs;
}