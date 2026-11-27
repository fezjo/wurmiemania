// 008518f0 FUN_008518f0 size=238

void FUN_008518f0(int param_1)

{
  bool bVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  if (*(char *)(param_1 + 0x218) == '\0') {
    puStack_c = (undefined1 *)0x85190f;
    local_8 = param_1;
    bVar1 = FUN_00840b60(param_1);
    if (bVar1) {
      puStack_10 = &LAB_008519db;
      uStack_14 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_14;
      *(undefined1 *)(local_8 + 0x218) = 1;
      puStack_c = (undefined1 *)((int)register0x00000010 + -4);
      bVar1 = FUN_00850e90(*(int *)(local_8 + 0x20c));
      if (bVar1) {
        FUN_008514fc(*(int *)(local_8 + 0x208));
        FUN_008514fc(*(int *)(local_8 + 0x20c));
      }
      else {
        bVar1 = FUN_00850e90(*(int *)(local_8 + 0x208));
        if (bVar1) {
          FUN_008514fc(*(int *)(local_8 + 0x20c));
          FUN_008514fc(*(int *)(local_8 + 0x208));
        }
        else {
          FUN_008514fc(*(int *)(local_8 + 0x20c));
          FUN_008514fc(*(int *)(local_8 + 0x208));
        }
      }
      *in_FS_OFFSET = uStack_14;
      *(undefined1 *)(local_8 + 0x218) = 0;
      return;
    }
  }
  return;
}

