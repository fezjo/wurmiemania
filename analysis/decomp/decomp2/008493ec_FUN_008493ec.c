// 008493ec FUN_008493ec size=219

void FUN_008493ec(undefined *param_1)

{
  undefined4 uVar1;
  int iVar2;
  ushort uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined *local_c;
  undefined4 local_8;
  
  local_c = (undefined *)0x0;
  puStack_1c = (undefined1 *)0x849405;
  local_8 = param_1;
  FUN_00804de4((int)param_1);
  puStack_20 = &LAB_008494c7;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  do {
    do {
      uVar1 = FUN_00849390(&local_8,DAT_008c2cb4);
    } while ((char)uVar1 != '\0');
    uVar1 = FUN_00849390(&local_8,&DAT_008494e0);
  } while ((((char)uVar1 != '\0') ||
           (uVar1 = FUN_00849390(&local_8,DAT_008c2cb8), (char)uVar1 != '\0')) ||
          (uVar1 = FUN_00849390(&local_8,DAT_008c2cbc), (char)uVar1 != '\0'));
  if (local_8 != (undefined *)0x0) {
    uVar3 = 8;
    do {
      FUN_0084918c(uVar3,(int *)&local_c);
      iVar2 = FUN_00808a98(local_8,local_c);
      if (iVar2 == 0) break;
      uVar3 = uVar3 + 1;
    } while (uVar3 != 0x256);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_008494ce;
  puStack_20 = (undefined1 *)0x8494c6;
  FUN_00804958((int *)&local_c,2);
  return;
}

