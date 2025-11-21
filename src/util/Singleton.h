// [kj note]
// this class can't make singleton object so we should use IFaceSingleton.h
// to create singleton instance

#ifndef SINGLETON_H
#define SINGLETON_H

#include <mutex>

template<typename T>
class Singleton
{
protected:
    Singleton<T>() {}
    virtual ~Singleton<T>() {}

public:
    static T* getInstance()
    {
        static std::mutex  s_lock;
        std::lock_guard<std::mutex>  lg(s_lock);
        if (!m_pInstance)
        {
            m_pInstance = new T();
        }
        return m_pInstance;
    }

    static void deleteInstance()
    {
        static std::mutex  s_lock;
        std::lock_guard<std::mutex>  lg(s_lock);
        if (m_pInstance != nullptr)
        {
            delete m_pInstance;
            m_pInstance = nullptr;
        }
    }

private:
    static T*    m_pInstance;
};

template<typename T> T* Singleton<T>::m_pInstance = nullptr;

#endif // SINGLETON_H
