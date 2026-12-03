#pragma once

#include <algorithm>
#include <functional>
#include <string>
#include <tuple>
#include <type_traits>
#include <zx/maybe.hpp>

namespace zx
{

namespace predicates
{

template <class Impl, class T>
using has_test_impl = decltype(std::declval<const Impl&>().test(std::declval<const T&>()));

template <class Impl, class T>
struct has_test : is_detected<has_test_impl, Impl, T>
{
};

template <class L, class R>
using is_equality_comparable_impl = decltype(std::declval<const L&>() == std::declval<const R&>());

template <class L, class R>
struct is_equality_comparable : is_detected<is_equality_comparable_impl, L, R>
{
};

template <class Impl>
struct predicate_interface_t
{
    Impl m_impl;

    template <class T>
    bool test(const T& value) const
    {
        if constexpr (has_test<Impl, T>::value)
        {
            return m_impl.test(value);
        }
        else if constexpr (is_equality_comparable<Impl, T>::value)
        {
            return value == m_impl;
        }
        else
        {
            static_assert(
                always_false<Impl, T>::value,
                "predicate implementation needs to provide a test() method or be directly comparable to the tested value");
        }
    }

    template <class T>
    bool operator()(const T& value) const
    {
        return test(value);
    }
};

template <class Impl>
predicate_interface_t(Impl&&) -> predicate_interface_t<std::decay_t<Impl>>;

template <class T>
constexpr auto to_predicate_interface(T&& value) -> predicate_interface_t<std::decay_t<T>>
{
    return predicate_interface_t<std::decay_t<T>>{ std::forward<T>(value) };
}

template <class T>
constexpr auto to_predicate_interface(predicate_interface_t<T> pred) -> predicate_interface_t<T>
{
    return pred;
}

namespace detail
{

struct eq_fn
{
    template <class T>
    struct impl_t
    {
        T m_expected;

        template <class U>
        bool test(const U& value) const
        {
            return value == m_expected;
        }
    };

    template <class T>
    constexpr auto operator()(T expected) const
    {
        return predicate_interface_t{ impl_t<T>{ std::move(expected) } };
    }
};

struct ne_fn
{
    template <class T>
    struct impl_t
    {
        T m_expected;

        template <class U>
        bool test(const U& value) const
        {
            return value != m_expected;
        }
    };

    template <class T>
    constexpr auto operator()(T expected) const
    {
        return predicate_interface_t{ impl_t<T>{ std::move(expected) } };
    }
};

struct gt_fn
{
    template <class T>
    struct impl_t
    {
        T m_expected;

        template <class U>
        bool test(const U& value) const
        {
            return value > m_expected;
        }
    };

    template <class T>
    constexpr auto operator()(T expected) const
    {
        return predicate_interface_t{ impl_t<T>{ std::move(expected) } };
    }
};

struct lt_fn
{
    template <class T>
    struct impl_t
    {
        T m_expected;

        template <class U>
        bool test(const U& value) const
        {
            return value < m_expected;
        }
    };

    template <class T>
    constexpr auto operator()(T expected) const
    {
        return predicate_interface_t{ impl_t<T>{ std::move(expected) } };
    }
};

struct le_fn
{
    template <class T>
    struct impl_t
    {
        T m_expected;

        template <class U>
        bool test(const U& value) const
        {
            return value <= m_expected;
        }
    };

    template <class T>
    constexpr auto operator()(T expected) const
    {
        return predicate_interface_t{ impl_t<T>{ std::move(expected) } };
    }
};

struct ge_fn
{
    template <class T>
    struct impl_t
    {
        T m_expected;

        template <class U>
        bool test(const U& value) const
        {
            return value >= m_expected;
        }
    };

    template <class T>
    constexpr auto operator()(T expected) const
    {
        return predicate_interface_t{ impl_t<T>{ std::move(expected) } };
    }
};

struct divisible_by_fn
{
    template <class T>
    struct impl_t
    {
        T m_divisor;

        template <class U>
        bool test(const U& value) const
        {
            return value % m_divisor == 0;
        }
    };

    template <class T>
    constexpr auto operator()(T divisor) const
    {
        return predicate_interface_t{ impl_t<T>{ std::move(divisor) } };
    }
};

struct any_fn
{
    template <class Predicates>
    struct impl_t
    {
        Predicates m_predicates;

        impl_t(Predicates predicates) : m_predicates(std::move(predicates)) { }

        template <class T>
        bool test(const T& value) const
        {
            return std::apply([&](const auto&... pred) { return (... || pred.test(value)); }, m_predicates);
        }
    };

    template <class... Predicates>
    constexpr auto operator()(Predicates&&... predicates) const
    {
        return predicate_interface_t{ impl_t{
            std::tuple{ to_predicate_interface(std::forward<Predicates>(predicates))... } } };
    }
};

struct all_fn
{
    template <class Predicates>
    struct impl_t
    {
        Predicates m_predicates;

        impl_t(Predicates predicates) : m_predicates(std::move(predicates)) { }

        template <class T>
        bool test(const T& value) const
        {
            return std::apply([&](const auto&... pred) { return (... && pred.test(value)); }, m_predicates);
        }
    };

    template <class... Predicates>
    constexpr auto operator()(Predicates&&... predicates) const
    {
        return predicate_interface_t{ impl_t{
            std::tuple{ to_predicate_interface(std::forward<Predicates>(predicates))... } } };
    }
};

struct is_not_fn
{
    template <class Predicate>
    struct impl_t
    {
        Predicate m_predicate;

        impl_t(Predicate predicate) : m_predicate(std::move(predicate)) { }

        template <class T>
        bool test(const T& value) const
        {
            return !m_predicate.test(value);
        }
    };

    template <class Predicate>
    constexpr auto operator()(Predicate&& predicate) const
    {
        return predicate_interface_t{ impl_t{ to_predicate_interface(std::forward<Predicate>(predicate)) } };
    }
};

struct items_all_fn
{
    template <class Predicate>
    struct impl_t
    {
        Predicate m_predicate;

        impl_t(Predicate predicate) : m_predicate(std::move(predicate)) { }

        template <class Range>
        bool test(const Range& range) const
        {
            return std::all_of(
                std::begin(range), std::end(range), [&](const auto& element) { return m_predicate.test(element); });
        }
    };

    template <class Predicate>
    constexpr auto operator()(Predicate&& predicate) const
    {
        return predicate_interface_t{ impl_t{ to_predicate_interface(std::forward<Predicate>(predicate)) } };
    }
};

struct items_any_fn
{
    template <class Predicate>
    struct impl_t
    {
        Predicate m_predicate;

        impl_t(Predicate predicate) : m_predicate(std::move(predicate)) { }

        template <class Range>
        bool test(const Range& range) const
        {
            return std::any_of(
                std::begin(range), std::end(range), [&](const auto& element) { return m_predicate.test(element); });
        }
    };

    template <class Predicate>
    constexpr auto operator()(Predicate&& predicate) const
    {
        return predicate_interface_t{ impl_t{ to_predicate_interface(std::forward<Predicate>(predicate)) } };
    }
};

struct items_none_fn
{
    template <class Predicate>
    struct impl_t
    {
        Predicate m_predicate;

        impl_t(Predicate predicate) : m_predicate(std::move(predicate)) { }

        template <class Range>
        bool test(const Range& range) const
        {
            return !std::any_of(
                std::begin(range), std::end(range), [&](const auto& element) { return m_predicate.test(element); });
        }
    };

    template <class Predicate>
    constexpr auto operator()(Predicate&& predicate) const
    {
        return predicate_interface_t{ impl_t{ to_predicate_interface(std::forward<Predicate>(predicate)) } };
    }
};

struct items_count_fn
{
    template <class Predicate>
    struct impl_t
    {
        Predicate m_predicate;

        impl_t(Predicate predicate) : m_predicate(std::move(predicate)) { }

        template <class Range>
        bool test(const Range& range) const
        {
            return m_predicate.test(std::distance(std::begin(range), std::end(range)));
        }
    };

    template <class Predicate>
    constexpr auto operator()(Predicate&& predicate) const
    {
        return predicate_interface_t{ impl_t{ to_predicate_interface(std::forward<Predicate>(predicate)) } };
    }
};

struct items_are_fn
{
    template <class... Predicates>
    struct impl_t
    {
        std::tuple<Predicates...> m_predicates;

        impl_t(Predicates... predicates) : m_predicates(std::move(predicates)...) { }

        template <class Range>
        bool test(const Range& range) const
        {
            auto begin = std::begin(range);
            const auto end = std::end(range);
            return std::apply(
                [&](const auto&... pred)
                { return (... && (begin != end && pred.test(*begin++) && true)) && (begin == end); },
                m_predicates);
        }
    };

    template <class... Predicates>
    constexpr auto operator()(Predicates&&... predicates) const
    {
        return predicate_interface_t{ impl_t{ to_predicate_interface(std::forward<Predicates>(predicates))... } };
    }
};

struct result_of_fn
{
    template <class Func, class Predicate>
    struct impl_t
    {
        Func m_func;
        Predicate m_predicate;

        impl_t(Func func, Predicate predicate) : m_func(std::move(func)), m_predicate(std::move(predicate)) { }

        template <class T>
        bool test(const T& value) const
        {
            return m_predicate.test(std::invoke(m_func, value));
        }
    };

    template <class Func>
    struct proxy_t
    {
        Func m_func;

        template <class Predicate>
        auto operator()(Predicate&& predicate) const
        {
            return predicate_interface_t{ impl_t{ m_func, to_predicate_interface(std::forward<Predicate>(predicate)) } };
        }
    };

    template <class Func>
    auto operator()(Func&& func) const
    {
        return proxy_t<std::decay_t<Func>>{ std::forward<Func>(func) };
    }
};

struct property_fn
{
    template <class Type, class Class>
    auto operator()(Type (Class::*member)() const) const
    {
        return result_of_fn{}(member);
    }
};

struct field_fn
{
    template <class Type, class Class>
    auto operator()(Type Class::* member) const
    {
        return result_of_fn{}(member);
    }
};

}  // namespace detail

inline constexpr auto eq = detail::eq_fn{};
inline constexpr auto ne = detail::ne_fn{};
inline constexpr auto gt = detail::gt_fn{};
inline constexpr auto lt = detail::lt_fn{};
inline constexpr auto le = detail::le_fn{};
inline constexpr auto ge = detail::ge_fn{};

inline constexpr auto divisible_by = detail::divisible_by_fn{};

inline constexpr auto any = detail::any_fn{};
inline constexpr auto all = detail::all_fn{};
inline constexpr auto is_not = detail::is_not_fn{};

inline constexpr auto items_all = detail::items_all_fn{};
inline constexpr auto items_any = detail::items_any_fn{};
inline constexpr auto items_none = detail::items_none_fn{};
inline constexpr auto items_count = detail::items_count_fn{};
inline constexpr auto items_are = detail::items_are_fn{};

inline constexpr auto result_of = detail::result_of_fn{};
inline constexpr auto field = detail::field_fn{};
inline constexpr auto property = detail::property_fn{};

}  // namespace predicates
}  // namespace zx
