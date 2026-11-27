// 0086d800 FUN_0086d800 size=156

void FUN_0086d800(void)

{
  undefined1 *puVar1;
  int iVar2;
  char *pcVar3;
  int *piVar4;
  ushort uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (undefined4 *)0x0;
  puStack_20 = &LAB_0086d8a6;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_28 = (undefined1 *)0x86d821;
  local_8 = glGetError();
  if (local_8 != 0) {
    uVar5 = 0;
    puStack_2c = &LAB_0086d856;
    uStack_30 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_30;
    puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
    while( true ) {
      iVar2 = glGetError();
      puVar1 = puStack_28;
      if ((iVar2 == 0) || (5 < uVar5)) break;
      uVar5 = uVar5 + 1;
    }
    *in_FS_OFFSET = uStack_30;
    if (DAT_008c353c == '\0') {
      puStack_28 = (undefined1 *)local_8;
      puStack_2c = (undefined1 *)0x86d872;
      pcVar3 = (char *)gluErrorString(local_8,uStack_30,puVar1);
      puStack_28 = (undefined1 *)0x86d87c;
      FUN_00804b2c((int *)&local_c,pcVar3);
      puStack_28 = (undefined1 *)0x86d88b;
      piVar4 = FUN_0080c3ac((int *)PTR_DAT_0086d77c,'\x01',local_c);
      puStack_28 = (undefined1 *)0x86d890;
      FUN_00804350((int)piVar4);
    }
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0086d8ad;
  puStack_20 = (undefined1 *)0x86d8a5;
  FUN_00804934((int *)&local_c);
  return;
}

