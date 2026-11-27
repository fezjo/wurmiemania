// 00839294 FUN_00839294 size=178

void FUN_00839294(int *param_1,char param_2)

{
  int iVar1;
  int *piVar2;
  byte extraout_DL;
  undefined4 auStack_1c [4];
  
  piVar2 = FUN_00803f50(param_1,param_2);
  FUN_0085856c(*(int *)PTR_DAT_008c3eb8,(int)piVar2);
  iVar1 = piVar2[0x28];
  if ((iVar1 == 0) || ((*(byte *)(iVar1 + 0x1c) & 8) != 0)) {
    (**(code **)(*piVar2 + 0x68))(piVar2,0);
  }
  else {
    FUN_0083b254(iVar1,0xb039,0,piVar2);
    (**(code **)(*piVar2 + 0x68))(piVar2,0);
    FUN_00839a5c((int)piVar2,auStack_1c);
    FUN_00803d80(piVar2,0xffffffff,auStack_1c);
    piVar2[0x28] = 0;
  }
  FUN_00803b84((int *)piVar2[0x1b]);
  piVar2[0x1b] = 0;
  FUN_00803b84((int *)piVar2[0x1d]);
  FUN_00803b84((int *)piVar2[0x1a]);
  FUN_00809550(piVar2[0x19]);
  FUN_00821ad8(piVar2,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00803f38(piVar2);
  }
  return;
}

