// 00818e70 FUN_00818e70 size=150

void FUN_00818e70(undefined **param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined **ppuVar1;
  int iVar2;
  HMODULE pHVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined *puVar4;
  undefined4 uStack_11c;
  undefined1 *puStack_118;
  undefined1 *puStack_114;
  byte local_108 [256];
  undefined4 local_8;
  
  puStack_114 = local_108 + 0x104;
  local_8 = (undefined *)0x0;
  puStack_118 = &LAB_00818f06;
  uStack_11c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_11c;
  if ((param_1 != (undefined **)PTR_PTR_00817974) && (param_1 != *(undefined ***)(param_4 + -8))) {
    iVar2 = param_4;
    ppuVar1 = (undefined **)FUN_00803b10((int)param_1);
    FUN_00818e70(ppuVar1,extraout_EDX,extraout_ECX,iVar2);
    FUN_00803ad4((int)param_1,local_108);
    FUN_00804b98(&local_8,local_108);
    puVar4 = local_8;
    iVar2 = FUN_00805cb4(param_1);
    pHVar3 = (HMODULE)FUN_00805d04(iVar2);
    FUN_00818d08(puVar4,pHVar3,(undefined4 *)(param_4 + -4));
  }
  *in_FS_OFFSET = uStack_11c;
  puStack_114 = &LAB_00818f0d;
  puStack_118 = (undefined1 *)0x818f05;
  FUN_00804934(&local_8);
  return;
}

