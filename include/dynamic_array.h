#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <iterator>
#include <memory_resource>
#include <stdexcept>


template<typename T>
class DynamicArray final
{
public:
    using value_type = T;
    using size_type = size_t;
    using reference = T&;
    using const_reference = const T&;
    using pointer = T*;
    using const_pointer = const T*;

    class Iterator
    {
    public:
        using iterator_category = std::random_access_iterator_tag;
        using difference_type = std::ptrdiff_t;
        using value_type = T;
        using pointer = T*;
        using reference = T&;

        pointer m_ptr;

        explicit Iterator(pointer ptr) : m_ptr(ptr) {}

        reference operator*() const { return *m_ptr; }
        pointer operator->() const { return m_ptr; }
        Iterator& operator++() { ++m_ptr; return *this; }
        Iterator operator++(int) { Iterator temp = *this; ++*this; return temp; }
        Iterator& operator--() { --m_ptr; return *this; }
        Iterator operator--(int) { Iterator temp = *this; --*this; return temp; }
        Iterator& operator+=(difference_type n) { m_ptr += n; return *this; }
        Iterator operator+(difference_type n) const { return Iterator(m_ptr + n); }
        Iterator& operator-=(difference_type n) { m_ptr -= n; return *this; }
        Iterator operator-(difference_type n) const { return Iterator(m_ptr - n); }
        difference_type operator-(const Iterator& rhs) const { return m_ptr - rhs.m_ptr; }
        reference operator[](difference_type n) const { return m_ptr[n]; }
        bool operator==(const Iterator& rhs) const { return m_ptr == rhs.m_ptr; }
        bool operator!=(const Iterator& rhs) const { return m_ptr != rhs.m_ptr; }
        bool operator<(const Iterator& rhs) const { return m_ptr < rhs.m_ptr; }
        bool operator<=(const Iterator& rhs) const { return m_ptr <= rhs.m_ptr; }
        bool operator>(const Iterator& rhs) const { return m_ptr > rhs.m_ptr; }
        bool operator>=(const Iterator& rhs) const { return m_ptr >= rhs.m_ptr; }
    };

private:
    std::pmr::polymorphic_allocator<T> m_allocator;
    pointer m_data = nullptr;
    size_type m_size = 0;
    size_type m_capacity = 0;

public:
    explicit DynamicArray(std::pmr::memory_resource* resource);
    DynamicArray(size_type size, std::pmr::memory_resource* resource);
    DynamicArray(size_type size, const T& value, std::pmr::memory_resource* resource);
    ~DynamicArray() noexcept;

    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;
    DynamicArray(DynamicArray&&) = delete;
    DynamicArray& operator=(DynamicArray&&) = delete;

    Iterator begin() noexcept;
    Iterator end() noexcept;

    reference operator[](size_type index);
    const_reference operator[](size_type index) const;
    reference at(size_type index);
    const_reference at(size_type index) const;
    reference front();
    const_reference front() const;
    reference back();
    const_reference back() const;
    pointer data() noexcept;
    const_pointer data() const noexcept;

    size_type size() const noexcept;
    size_type capacity() const noexcept;
    bool empty() const noexcept;

    void push_back(const T& value);
    void pop_back();
    void clear() noexcept;
    void resize(size_type new_size);
    void resize(size_type new_size, const T& value);
};

template<typename T>
DynamicArray<T>::DynamicArray(std::pmr::memory_resource* resource)
    : m_allocator(resource), m_data(nullptr), m_size(0), m_capacity(0) {}

template<typename T>
DynamicArray<T>::DynamicArray(size_type size, std::pmr::memory_resource* resource)
    : m_allocator(resource), m_data(nullptr), m_size(0), m_capacity(0)
{
    resize(size);
}

template<typename T>
DynamicArray<T>::DynamicArray(size_type size, const T& value, std::pmr::memory_resource* resource)
    : m_allocator(resource), m_data(nullptr), m_size(0), m_capacity(0)
{
    resize(size, value);
}

template<typename T>
DynamicArray<T>::~DynamicArray() noexcept { clear(); }

template<typename T>
DynamicArray<T>::Iterator DynamicArray<T>::begin() noexcept { return Iterator(m_data); }

template<typename T>
DynamicArray<T>::Iterator DynamicArray<T>::end() noexcept { return Iterator(m_data + m_size); }

template<typename T>
DynamicArray<T>::reference DynamicArray<T>::operator[](size_type index) { return m_data[index]; }

template<typename T>
DynamicArray<T>::const_reference DynamicArray<T>::operator[](size_type index) const { return m_data[index]; }

template<typename T>
DynamicArray<T>::reference DynamicArray<T>::at(size_type index)
{
    if (index >= m_size) throw std::out_of_range("Index out of range");
    return m_data[index];
}

template<typename T>
DynamicArray<T>::const_reference DynamicArray<T>::at(size_type index) const
{
    if (index >= m_size) throw std::out_of_range("Index out of range");
    return m_data[index];
}

template<typename T>
DynamicArray<T>::reference DynamicArray<T>::front()
{
    if (empty()) throw std::out_of_range("Array is empty");
    return m_data[0];
}

template<typename T>
DynamicArray<T>::const_reference DynamicArray<T>::front() const
{
    if (empty()) throw std::out_of_range("Array is empty");
    return m_data[0];
}

template<typename T>
DynamicArray<T>::reference DynamicArray<T>::back()
{
    if (empty()) throw std::out_of_range("Array is empty");
    return m_data[m_size - 1];
}

template<typename T>
DynamicArray<T>::const_reference DynamicArray<T>::back() const
{
    if (empty()) throw std::out_of_range("Array is empty");
    return m_data[m_size - 1];
}

template<typename T>
DynamicArray<T>::pointer DynamicArray<T>::data() noexcept { return m_data; }

template<typename T>
DynamicArray<T>::const_pointer DynamicArray<T>::data() const noexcept { return m_data; }

template<typename T>
DynamicArray<T>::size_type DynamicArray<T>::size() const noexcept { return m_size; }

template<typename T>
DynamicArray<T>::size_type DynamicArray<T>::capacity() const noexcept { return m_capacity; }

template<typename T>
bool DynamicArray<T>::empty() const noexcept { return m_size == 0; }

template<typename T>
void DynamicArray<T>::push_back(const T& value)
{
    if (m_size >= m_capacity)
    {
        size_type new_capacity = (m_capacity == 0) ? 1 : m_capacity * 2;
        size_type old_capacity = m_capacity;
        pointer old_data = m_data;

        m_data = m_allocator.allocate(new_capacity);

        m_capacity = new_capacity;

        if (old_data != nullptr)
        {
            for (size_type i = 0; i < m_size; ++i)
                m_allocator.construct(m_data + i, old_data[i]);
            for (size_type i = 0; i < m_size; ++i)
                m_allocator.destroy(old_data + i);
            m_allocator.deallocate(old_data, old_capacity);
        }
    }

    m_allocator.construct(m_data + m_size, value);
    ++m_size;
}

template<typename T>
void DynamicArray<T>::pop_back()
{
    if (empty()) throw std::out_of_range("Array is empty");
    m_allocator.destroy(m_data + m_size - 1);
    --m_size;
}

template<typename T>
void DynamicArray<T>::clear() noexcept
{
    for (size_type i = 0; i < m_size; ++i)
        m_allocator.destroy(m_data + i);

    if (m_data != nullptr)
    {
        m_allocator.deallocate(m_data, m_capacity);
        m_data = nullptr;
    }

    m_size = 0;
    m_capacity = 0;
}

template<typename T>
void DynamicArray<T>::resize(size_type new_size)
{
    if (new_size == m_size) return;

    if (new_size < m_size)
    {
        for (size_type i = new_size; i < m_size; ++i)
            m_allocator.destroy(m_data + i);
        m_size = new_size;
    }
    else
    {
        if (new_size > m_capacity)
        {
            size_type new_capacity = new_size;
            pointer new_data = m_allocator.allocate(new_capacity);

            if (m_data != nullptr)
            {
                for (size_type i = 0; i < m_size; ++i)
                    m_allocator.construct(new_data + i, m_data[i]);
                for (size_type i = 0; i < m_size; ++i)
                    m_allocator.destroy(m_data + i);
                m_allocator.deallocate(m_data, m_capacity);
            }

            m_data = new_data;
            m_capacity = new_capacity;
        }

        for (size_type i = m_size; i < new_size; ++i)
            m_allocator.construct(m_data + i);
        m_size = new_size;
    }
}

template<typename T>
void DynamicArray<T>::resize(size_type new_size, const T& value)
{
    if (new_size == m_size) return;

    if (new_size < m_size)
    {
        for (size_type i = new_size; i < m_size; ++i)
            m_allocator.destroy(m_data + i);
        m_size = new_size;
    }
    else
    {
        if (new_size > m_capacity)
        {
            size_type new_capacity = new_size;
            pointer new_data = m_allocator.allocate(new_capacity);

            if (m_data != nullptr)
            {
                for (size_type i = 0; i < m_size; ++i)
                    m_allocator.construct(new_data + i, m_data[i]);
                for (size_type i = 0; i < m_size; ++i)
                    m_allocator.destroy(m_data + i);
                m_allocator.deallocate(m_data, m_capacity);
            }

            m_data = new_data;
            m_capacity = new_capacity;
        }

        for (size_type i = m_size; i < new_size; ++i)
            m_allocator.construct(m_data + i, value);
        m_size = new_size;
    }
}


#endif // DYNAMIC_ARRAY_H
