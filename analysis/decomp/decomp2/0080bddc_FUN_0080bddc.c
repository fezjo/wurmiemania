// 0080bddc FUN_0080bddc size=101

void FUN_0080bddc(void)

{
  uint uVar1;
  int extraout_ECX;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  char *in_stack_00000004;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (byte *)0x0;
  puStack_18 = &LAB_0080be41;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  for (iVar2 = 1; *(int *)(iVar2 * 4 + 0x8c5768) != -1; iVar2 = iVar2 + 1) {
    if (iVar2 == 7) goto LAB_0080be2b;
  }
  FUN_00804b2c(&local_8,in_stack_00000004);
  uVar1 = FUN_00808d80(local_8,0,extraout_ECX);
  *(uint *)(iVar2 * 4 + 0x8c5768) = uVar1;
LAB_0080be2b:
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0080be48;
  puStack_18 = (undefined1 *)0x80be40;
  FUN_00804934(&local_8);
  return;
}

