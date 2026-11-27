// 00875fc4 FUN_00875fc4 size=127

void FUN_00875fc4(int *param_1,char param_2)

{
  int *piVar1;
  undefined4 uVar2;
  
  if (param_2 != *(char *)((int)param_1 + 0x22)) {
    *(char *)((int)param_1 + 0x22) = param_2;
    if (param_1[1] == 0) {
      piVar1 = (int *)param_1[1];
      uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_008736f0);
      if (((char)uVar2 == '\0') &&
         (uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_008731f0), (char)uVar2 == '\0')) {
        (**(code **)(*param_1 + 0x10))(param_1,param_1);
        return;
      }
    }
    piVar1 = (int *)param_1[1];
    uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_008736f0);
    if ((char)uVar2 != '\0') {
      FUN_00877e94((int)piVar1);
    }
    piVar1 = (int *)param_1[1];
    uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_008731f0);
    if ((char)uVar2 != '\0') {
      FUN_00877390((int)piVar1);
    }
  }
  return;
}

