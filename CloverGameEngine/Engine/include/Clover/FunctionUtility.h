#pragma once

#pragma once
#include <functional>
#include <memory>



//templates used for binding different type of functions as callback
//takes in different types of functions and returns lambda of that function/method
//used for binding fucntions 

// Free function or lambda
inline std::function<void()> Bind(void(*func)()) {
    return func;
}

// Free function or lambda
template <typename Func, typename... Args>
auto Bind(Func&& func, Args&&... args)
{
    return [f = std::forward<Func>(func),
        tup = std::make_tuple(std::forward<Args>(args)...)]() mutable {
        std::apply(f, tup);
    };
}

// Member function + raw pointer
template <typename T, typename... Args>
auto Bind(T* obj, void (T::* method)(Args...), Args&&... args)
{
    return [obj, method,
        tup = std::make_tuple(std::forward<Args>(args)...)]() mutable {
        std::apply([obj, method](Args&&... unpacked) {
            (obj->*method)(std::forward<Args>(unpacked)...);
        }, std::move(tup));
    };
}

// Member function + shared_ptr
template <typename T, typename... Args>
auto Bind(std::shared_ptr<T> obj, void (T::* method)(Args...), Args&&... args)
{
    return [obj, method,
        tup = std::make_tuple(std::forward<Args>(args)...)]() mutable {
        std::apply([obj, method](Args&&... unpacked) {
            (obj.get()->*method)(std::forward<Args>(unpacked)...);
            }, std::move(tup));
        };
}

// Member function + weak_ptr
template <typename T, typename... Args>
auto Bind(std::weak_ptr<T> weak, void (T::* method)(Args...), Args&&... args)
{
    return [weak, method,
        tup = std::make_tuple(std::forward<Args>(args)...)]() mutable {
        if (auto obj = weak.lock())
        {
            std::apply([obj, method](Args&&... unpacked) {
                (obj.get()->*method)(std::forward<Args>(unpacked)...);
            }, std::move(tup));
        }
    };
}

// Member function with one runtime parameter like: OnBeginOverlap
template <typename T, typename Arg>
auto Bind(std::shared_ptr<T> obj, void (T::* method)(Arg)) {
    return [obj, method](Arg arg) {
        (obj.get()->*method)(arg);
    };
}
//same for weak ptr
template <typename T, typename Arg>
auto Bind(std::weak_ptr<T> weak, void (T::* method)(Arg)) {
    return [weak, method](Arg arg) {
        if (auto obj = weak.lock()) {
            (obj.get()->*method)(arg);
        }
    };
}