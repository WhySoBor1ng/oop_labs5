#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <memory_resource>
#include <list>
#include "allocator_block.h"


class DynamicBlockResource final : public std::pmr::memory_resource
{
private:
    size_t m_block_size = 128;
    void* m_main_block;
    size_t m_allocated_size = 0;
    std::list<block_t> m_blocks;

public:
    explicit DynamicBlockResource(size_t block_size);
    ~DynamicBlockResource() noexcept override;

private:
    void* do_allocate(size_t bytes, size_t alignment) override;
    void do_deallocate(void* ptr, size_t bytes, size_t alignment) noexcept override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;

public:
    DynamicBlockResource(const DynamicBlockResource& rhs) = delete;
    DynamicBlockResource(DynamicBlockResource&& rhs) noexcept = delete;

    DynamicBlockResource& operator=(const DynamicBlockResource& rhs) = delete;
    DynamicBlockResource& operator=(DynamicBlockResource&& rhs) = delete;
};

#endif // ALLOCATOR_H
