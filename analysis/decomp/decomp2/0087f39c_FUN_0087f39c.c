// 0087f39c FUN_0087f39c size=181

void FUN_0087f39c(int *param_1,int *param_2,char param_3,char param_4)

{
  undefined4 uVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  
  if (param_3 != '\0') {
    if (param_1[0x17] != 0) {
      *(int **)(param_1[0x17] + 0x60) = param_1;
    }
    if (*(char *)((int)param_2 + 0xfa) == '\0') {
      FUN_008779c0(param_1[0x24],param_2);
      do {
        if (((*(byte *)(param_1 + 0xf) & 1) == 0) && ((char)param_2[0x3f] == '\0')) {
          (**(code **)(*param_1 + 0x44))(param_1,param_2);
          glCallList();
          uVar1 = extraout_ECX_00;
        }
        else {
          (**(code **)(*param_1 + 100))(param_1,param_2);
          uVar1 = extraout_ECX;
        }
        uVar1 = FUN_00877ce4(param_1[0x24],(int)param_2,uVar1);
      } while ((char)uVar1 != '\0');
    }
    else if (((*(byte *)(param_1 + 0xf) & 1) == 0) && ((char)param_2[0x3f] == '\0')) {
      (**(code **)(*param_1 + 0x44))(param_1,param_2);
      glCallList();
    }
    else {
      (**(code **)(*param_1 + 100))(param_1,param_2);
    }
  }
  if (param_4 != '\0') {
    (**(code **)(*param_1 + 0x6c))(param_1,0,*(int *)(param_1[0x18] + 0xc) + -1,param_2);
  }
  return;
}

