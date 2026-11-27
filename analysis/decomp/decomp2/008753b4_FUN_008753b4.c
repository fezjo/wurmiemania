// 008753b4 FUN_008753b4 size=93

void FUN_008753b4(int *param_1,int *param_2)

{
  undefined4 uVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  uint uVar2;
  
  if (param_2 == (int *)0x0) {
    FUN_0081995c(param_1,(undefined4 *)0x0);
  }
  else {
    uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_008728e4);
    if ((char)uVar1 == '\0') {
      FUN_0081995c(param_1,param_2);
    }
    else {
      uVar2 = 0;
      do {
        (**(code **)(*(int *)param_1[(uVar2 & 0x7f) + 0xc] + 8))
                  ((int *)param_1[(uVar2 & 0x7f) + 0xc],param_2[(uVar2 & 0x7f) + 0xc]);
        uVar2 = uVar2 + 1;
      } while ((char)uVar2 != '\x06');
      FUN_00803d80(param_1,extraout_EDX,extraout_ECX);
    }
  }
  return;
}

