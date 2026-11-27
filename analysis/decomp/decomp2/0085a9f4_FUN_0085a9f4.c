// 0085a9f4 FUN_0085a9f4 size=57

void FUN_0085a9f4(int param_1,int *param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(DAT_008c5be0 + 0x68);
  if ((iVar1 == 0) || (*(int *)(iVar1 + 0x23c) == 0)) {
    FUN_00804988(param_2,*(undefined4 **)(param_1 + 0x50));
  }
  else {
    FUN_00804988(param_2,*(undefined4 **)(iVar1 + 0x23c));
  }
  return;
}

