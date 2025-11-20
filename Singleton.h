#pragma once
#include <iostream>
#include <memory>

template <typename T>
class Singleton
{
public:
    static std::shared_ptr<T> GetInstance()
    {
        static std::once_flag flag;
        std::call_once(flag, [&]()
        {
            m_Instance = std::shared_ptr<T>(new T);
        });
        return m_Instance;
    }
public:
    ~Singleton()
    {
    }
protected:
    Singleton() = default;  //设置成protected,子类继承父类可以构造父类部分
    Singleton(const Singleton<T>& other) = delete;
    Singleton& operator=(const Singleton<T>& other) = delete;
protected:
    static std::shared_ptr<T> m_Instance;
};

template <typename T>
std::shared_ptr<T> Singleton<T>::m_Instance = nullptr;