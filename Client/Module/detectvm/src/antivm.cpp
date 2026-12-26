#include "../../TwelveSky2Module.h"
#include "antivm.hpp"
#include "../../anti/vmware.h"
#include "../../anti/virtualbox.h"

#include <stdio.h>
#include <string>

extern "C" {

    char* md_anti_vm(void) {
        static char res_vm[128] = {0};

        res_vm[0] = '\0';
        //if (DetectVM::IsVboxVM()) {
        //    sprintf(res_vm, "Running in vbox!" );
        //}
        //else if (DetectVM::IsVMwareVM()) {
        //    sprintf(res_vm, "Running in vmware!");
        //}
        //else if (DetectVM::IsVMwareVM()) {
        //    sprintf(res_vm, "Running in vmware!");
        //}
        //else {
        //    //printf("Not running in a VM!");
        //}

        //if (isVm){DetectVM::SelfDelete(); exit(-1);}

        if (vmware_devices())
        {
            sprintf(res_vm, "Running in VMWare (devices)!");
        }
        else if (vmware_mac())
        {
            sprintf(res_vm, "Running in VMWare (mac address)!");
        }
        else if (vbox_devices())
        {
            sprintf(res_vm, "Running in VBox (devices)!");
        }
        else if (vbox_mac())
        {
            sprintf(res_vm, "Running in VBox (mac address)!");
        }

        return res_vm;
    }

}
