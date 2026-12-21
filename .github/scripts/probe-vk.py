import os,ctypes as c
from pathlib import Path
d=Path('Studio isolated Vulkan').resolve()
os.environ.update(VK_LOADER_DEBUG='all',VK_DRIVER_FILES=str(d/'lvp_icd.x86_64.json'),VK_LOADER_LAYERS_DISABLE='~implicit~')
try:
 driver=c.WinDLL(str(d/'vulkan_lvp.dll'))
 print('driver load ok')
except OSError as e: print('driver load failed', e.winerror)
vk=c.WinDLL(str(d/'vulkan-1.dll'))
n=c.c_uint()
print('enumerate',vk.vkEnumerateInstanceExtensionProperties(None,c.byref(n),None), n.value)
arr=(c.c_char*260*n.value)()
vk.vkEnumerateInstanceExtensionProperties(None,c.byref(n),arr)
print('surface', [a.value for a in arr if b'surface' in a.value])
print('elevated',c.windll.shell32.IsUserAnAdmin())

v=c.c_uint(7)
print('icd negotiate',driver.vk_icdNegotiateLoaderICDInterfaceVersion(c.byref(v)),v.value)
get=driver.vk_icdGetInstanceProcAddr
get.restype=c.c_void_p
f=c.WINFUNCTYPE(c.c_int,c.c_void_p,c.POINTER(c.c_uint),c.c_void_p)(get(None,b'vkEnumerateInstanceExtensionProperties'))
print('icd enum',f(None,c.byref(n),None),n.value)
arr=(c.c_char*260*n.value)()
f(None,c.byref(n),arr)
print('icd', [a.value for a in arr if b'surface' in a.value])
