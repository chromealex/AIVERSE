#import <Foundation/Foundation.h>
#include <string>
#include <mach/mach.h>
#include <os/proc.h>
#include <cstdio>

void museumMemorySample() {
    task_vm_info_data_t vm{};
    mach_msg_type_number_t count=TASK_VM_INFO_COUNT;
    if(task_info(mach_task_self(),TASK_VM_INFO,(task_info_t)&vm,&count)==KERN_SUCCESS)
        std::fprintf(stderr,"[museum] footprint %llu MiB, available %zu MiB\n",
            (unsigned long long)(vm.phys_footprint>>20),os_proc_available_memory()>>20);
}

std::string museumBundleScene() {
    return std::string(NSBundle.mainBundle.resourcePath.UTF8String) + "/content/scene.json";
}
