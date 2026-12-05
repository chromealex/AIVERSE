// Indirect<T>: a member that owns one T on the heap, so a header can hold it with only a forward
// declaration of T (like C++26 std::indirect). Construction and destruction happen exactly where a
// plain T member's would (in member order, in the owner's out-of-line constructor / destructor), so
// replacing `T x_;` with `Indirect<T> x_;` keeps behaviour; access becomes `x_->` / `*x_`.
//
// Its purpose is build memory (docs/agents/contracts/build-testing.md "Build memory"): a class whose
// header no longer includes the heavy headers of its members. The owner's constructor and destructor
// must be defined out of line, in a .cpp that includes T's header. Not copyable; move transfers ownership.
#pragma once
#include <memory>
#include <utility>

namespace aiverse {

template <class T>
class Indirect {
public:
    Indirect() : p_(new T()) {}
    template <class... A>
    explicit Indirect(std::in_place_t, A&&... a) : p_(new T(std::forward<A>(a)...)) {}
    Indirect(const Indirect&) = delete;
    Indirect& operator=(const Indirect&) = delete;
    Indirect(Indirect&&) noexcept = default;
    Indirect& operator=(Indirect&&) noexcept = default;
    ~Indirect() = default;

    T* operator->() noexcept { return p_.get(); }
    const T* operator->() const noexcept { return p_.get(); }
    T& operator*() noexcept { return *p_; }
    const T& operator*() const noexcept { return *p_; }
    T* get() noexcept { return p_.get(); }
    const T* get() const noexcept { return p_.get(); }

private:
    std::unique_ptr<T> p_;
};

}  // namespace aiverse
