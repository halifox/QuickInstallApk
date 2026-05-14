#pragma once
#include <windows.h>

class ClassFactory : public IClassFactory {
public:
    ClassFactory();
    virtual ~ClassFactory() noexcept;

    // IUnknown
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv);
    STDMETHODIMP_(ULONG) AddRef();
    STDMETHODIMP_(ULONG) Release();

    // IClassFactory
    STDMETHODIMP CreateInstance(IUnknown* pUnkOuter, REFIID riid, void** ppv);
    STDMETHODIMP LockServer(BOOL fLock);

private:
    LONG m_refCount;
};
