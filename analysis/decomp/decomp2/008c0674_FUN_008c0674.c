// 008c0674 FUN_008c0674 size=140

void FUN_008c0674(uint *param_1)

{
  uint uVar1;
  uint uVar2;
  int extraout_EDX;
  int iVar3;
  int extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  uint local_c;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)0x8c0685;
  local_8 = param_1;
  FUN_00804de4((int)param_1);
  puStack_14 = &LAB_008c0700;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  uVar1 = FUN_00802b54();
  uVar2 = uVar1 - 100;
  iVar3 = extraout_EDX - (uint)(uVar1 < 100);
  if (SBORROW4(extraout_EDX,(uint)(uVar1 < 100))) {
    uVar2 = thunk_FUN_00802898(uVar2);
    iVar3 = extraout_EDX_00;
  }
  if ((int)uVar2 >> 0x1f != iVar3) {
    uVar2 = thunk_FUN_00802898(uVar2);
  }
  local_c = uVar2;
  if ((int)uVar2 < -100) {
    local_c = 0xffffff9c;
  }
  if (100 < (int)local_c) {
    local_c = 100;
  }
  FUN_008c0468(local_8,local_c);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_008c0707;
  puStack_14 = (undefined1 *)0x8c06ff;
  FUN_00804934(&local_8);
  return;
}

