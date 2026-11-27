// 0084d710 FUN_0084d710 size=213

void FUN_0084d710(HMENU param_1,ushort param_2,int param_3,undefined1 param_4,int param_5)

{
  int iVar1;
  int iVar2;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined *puVar4;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_14;
  undefined *local_10;
  undefined *local_c;
  undefined4 uStack_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (undefined *)0x0;
  local_10 = (undefined *)0x0;
  local_14 = 0;
  uStack_8 = (uint)param_2 << 0x10;
  puStack_24 = &LAB_0084d7e5;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  if ((uStack_8 & 0x100000) == 0) {
    iVar1 = FUN_0084cef8(*(int *)(param_5 + -4));
    uVar3 = extraout_EDX_00;
    if ((iVar1 != 0) && (iVar2 = FUN_0084baa4(iVar1), uVar3 = extraout_EDX_01, param_3 < iVar2)) {
      iVar1 = FUN_0084bab4(iVar1,param_3);
      uVar3 = extraout_EDX_02;
    }
  }
  else {
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    GetSubMenu(param_1,param_3);
    iVar1 = FUN_0084cef8(*(int *)(param_5 + -4));
    uVar3 = extraout_EDX;
  }
  if ((iVar1 != 0) && (*(int *)(iVar1 + 0x30) != 0)) {
    FUN_00804b1c((int *)&local_c,CONCAT31((int3)((uint)uVar3 >> 8),param_4));
    puVar4 = local_c;
    FUN_00804b1c((int *)&local_10,
                 CONCAT31((int3)((uint)*(undefined1 **)(iVar1 + 0x30) >> 8),
                          **(undefined1 **)(iVar1 + 0x30)));
    iVar2 = FUN_00808a98(local_10,puVar4);
    if (iVar2 == 0) {
      FUN_0084e55c(*(int *)(iVar1 + 0x30),&local_14);
    }
  }
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0084d7ec;
  puStack_24 = (undefined1 *)0x84d7e4;
  FUN_00804958(&local_14,3);
  return;
}

