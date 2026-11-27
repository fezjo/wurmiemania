// 00839678 FUN_00839678 size=150

void FUN_00839678(int *param_1,int param_2,int param_3,int param_4,int param_5)

{
  char cVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  
  cVar1 = FUN_0083b7e4(param_1,&param_5,&param_4);
  if ((cVar1 != '\0') &&
     ((((param_2 != param_1[0x10] || (param_3 != param_1[0x11])) || (param_5 != param_1[0x12])) ||
      (param_4 != param_1[0x13])))) {
    FUN_0083a4f4((int)param_1,*(char *)((int)param_1 + 0x57),'\0');
    param_1[0x10] = param_2;
    param_1[0x11] = param_3;
    param_1[0x12] = param_5;
    param_1[0x13] = param_4;
    FUN_00839710((int)param_1);
    (**(code **)(*param_1 + 0x7c))();
    FUN_0083b254((int)param_1,0x47,0,0);
    FUN_00803d80(param_1,extraout_EDX,extraout_ECX);
    if ((*(byte *)(param_1 + 7) & 1) == 0) {
      FUN_00803d80(param_1,extraout_EDX_00,extraout_ECX_00);
    }
  }
  return;
}

