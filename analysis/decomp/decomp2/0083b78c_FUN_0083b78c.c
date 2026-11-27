// 0083b78c FUN_0083b78c size=78

void FUN_0083b78c(int *param_1,int param_2)

{
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar1;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar2;
  
  FUN_00839c2c(param_1,param_1);
  (**(code **)(*param_1 + -0x10))(param_1,param_2);
  uVar1 = extraout_ECX;
  uVar2 = extraout_EDX;
  if ((*(byte *)(param_1 + 0x14) & 2) != 0) {
    FUN_0083a2e4(param_1,'\x01');
    uVar1 = extraout_ECX_00;
    uVar2 = extraout_EDX_00;
  }
  if ((*(byte *)(param_1 + 0x14) & 8) != 0) {
    FUN_00803d80(param_1,uVar2,uVar1);
  }
  FUN_0083b6a0(param_1,param_2,0,DAT_0083b7dc);
  return;
}

