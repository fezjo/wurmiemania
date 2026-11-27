// 00854654 FUN_00854654 size=168

void FUN_00854654(int *param_1,int *param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int *piVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 uVar4;
  undefined4 extraout_EDX_02;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  puStack_1c = &LAB_008546fc;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (param_2 == (int *)param_1[0x88]) goto LAB_008546e6;
  uVar4 = 0;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_2 == (int *)0x0) goto LAB_008546bf;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_1 == param_2) {
LAB_0085469e:
    puStack_18 = puVar1;
    FUN_00806798((undefined4 *)PTR_PTR_008c3ff4,&local_8);
    piVar3 = FUN_0080c3ac((int *)PTR_DAT_00816994,'\x01',local_8);
    FUN_00804350((int)piVar3);
    param_3 = extraout_ECX_01;
    uVar4 = extraout_EDX_01;
    puVar1 = puStack_18;
  }
  else {
    piVar3 = FUN_008509e8(param_2);
    puVar1 = puStack_18;
    if (param_1 != piVar3) goto LAB_0085469e;
    param_3 = extraout_ECX;
    uVar4 = extraout_EDX;
    if ((*(byte *)(param_1 + 7) & 1) == 0) {
      cVar2 = FUN_00803d80(param_2,extraout_EDX,extraout_ECX);
      param_3 = extraout_ECX_00;
      uVar4 = extraout_EDX_00;
      puVar1 = puStack_18;
      if (cVar2 == '\0') goto LAB_0085469e;
    }
  }
LAB_008546bf:
  puStack_18 = puVar1;
  param_1[0x88] = (int)param_2;
  if ((*(byte *)(param_1 + 7) & 1) == 0) {
    if (*(char *)((int)param_1 + 0x22e) != '\0') {
      FUN_00854a0c(param_1);
      param_3 = extraout_ECX_02;
      uVar4 = extraout_EDX_02;
    }
    FUN_00803d80(param_1,uVar4,param_3);
  }
LAB_008546e6:
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00854703;
  puStack_1c = (undefined1 *)0x8546fb;
  FUN_00804934(&local_8);
  return;
}

