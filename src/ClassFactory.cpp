#include "ClassFactory.h"
#include "ShellExt.h"

extern LONG g_dllRefCount;

ClassFactory::ClassFactory() : m_refCount(1) {
    InterlockedIncrement(&g_dllRefCount);
}

ClassFactory::~ClassFactory() noexcept {
    InterlockedDecrement(&g_dllRefCount);
}

STDMETHODIMP ClassFactory::QueryInterface(REFIID riid, void** ppv) {
    *ppv = (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IClassFactory))
           ? static_cast<IClassFactory*>(this) : nullptr;
    if (*ppv) {
        AddRef();
        return S_OK;
    }
    return E_NOINTERFACE;
}

STDMETHODIMP_(ULONG) ClassFactory::AddRef() {
    return InterlockedIncrement(&m_refCount);
}

STDMETHODIMP_(ULONG) ClassFactory::Release() {
    LONG refCount = InterlockedDecrement(&m_refCount);
    if (refCount == 0) delete this;
    return refCount;
}

STDMETHODIMP ClassFactory::CreateInstance(IUnknown* pUnkOuter, REFIID riid, void** ppv) {
    if (pUnkOuter) return CLASS_E_NOAGGREGATION;

    ShellExt* p = new ShellExt();
    HRESULT hr = p->QueryInterface(riid, ppv);
    p->Release();
    return hr;
}

STDMETHODIMP ClassFactory::LockServer(BOOL fLock) {
    if (fLock) InterlockedIncrement(&g_dllRefCount);
    else InterlockedDecrement(&g_dllRefCount);
    return S_OK;
}
