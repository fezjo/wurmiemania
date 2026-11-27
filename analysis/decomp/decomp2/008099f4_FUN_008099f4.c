// 008099f4 FUN_008099f4 size=189

void FUN_008099f4(int *param_1,byte *param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  byte local_100c [8];
  int *piStack_1004;
  undefined4 local_c;
  byte *local_8;
  
  piStack_1004 = param_1;
  local_c = param_3;
  local_8 = param_2;
  iVar1 = FUN_00804bf4((int)param_2);
  if (iVar1 < 0xc00) {
    iVar1 = FUN_00804bf4((int)local_8);
    uVar2 = FUN_008095e8(local_100c,(byte *)0xfff,local_8,param_4,local_c,iVar1);
    uVar3 = 0x1000;
  }
  else {
    uVar2 = FUN_00804bf4((int)local_8);
    uVar3 = uVar2;
  }
  if ((int)uVar2 < (int)(uVar3 - 1)) {
    FUN_00804a24(param_1,(undefined4 *)local_100c,uVar2);
  }
  else {
    while ((int)(uVar3 - 1) <= (int)uVar2) {
      uVar3 = uVar3 * 2;
      FUN_00804934(param_1);
      FUN_00804f80(param_1,uVar3);
      iVar1 = FUN_00804bf4((int)local_8);
      uVar2 = FUN_008095e8((byte *)*param_1,(byte *)(uVar3 - 1),local_8,param_4,local_c,iVar1);
    }
    FUN_00804f80(param_1,uVar2);
  }
  return;
}

