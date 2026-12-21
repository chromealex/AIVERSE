import os,ctypes as c
from pathlib import Path
from tools.studio.validate_staged_vulkan import hosted_driver
d=Path(os.environ['RUNNER_TEMP'])/'Studio isolated Vulkan'
try:
    with hosted_driver(d):
        raise ValueError('cleanup')
except ValueError as ex:
    assert str(ex)=='cleanup'
with hosted_driver(d):
    import textwrap
    os.environ.update(VK_DRIVER_FILES=str(d/'lvp_icd.x86_64.json'),VK_LOADER_LAYERS_DISABLE='~implicit~')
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

    assert any(a.value==b'VK_KHR_win32_surface' for a in arr)
