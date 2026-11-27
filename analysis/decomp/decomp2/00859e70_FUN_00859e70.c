// 00859e70 FUN_00859e70 size=251

void FUN_00859e70(int param_1)

{
  char cVar1;
  int *piVar2;
  DWORD DVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 *local_14;
  uint *local_10;
  char local_9;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = (uint *)0x0;
  local_14 = (undefined4 *)0x0;
  puStack_28 = &LAB_00859f80;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_30 = (undefined1 *)0x859e9a;
  local_8 = param_1;
  piVar2 = FUN_00859df8(param_1);
  if ((*(char *)(local_8 + 0x88) != '\0') && (*(int *)(local_8 + 0x48) == 0)) {
    puStack_30 = (undefined1 *)0x859eb9;
    FUN_0085a3c8(local_8);
  }
  puStack_30 = (undefined1 *)0x859ec3;
  FUN_00857e00((int)piVar2,(int *)&local_14);
  puStack_30 = (undefined1 *)0x859ece;
  FUN_00837220(local_14,(int *)&local_10);
  puStack_30 = (undefined1 *)0x859edb;
  FUN_0085a030(DAT_008c5bdc,local_10);
  local_9 = '\x01';
  puStack_34 = &LAB_00859f27;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(short *)(local_8 + 0x102) != 0) {
    puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
    (**(code **)(local_8 + 0x100))(*(undefined4 *)(local_8 + 0x104),local_8,&local_9);
  }
  if (local_9 != '\0') {
    FUN_00859d94();
  }
  *in_FS_OFFSET = uStack_38;
  puStack_30 = (undefined1 *)0x859f41;
  DVar3 = GetCurrentThreadId();
  if (DVar3 == *(DWORD *)PTR_DAT_008c4100) {
    puStack_30 = (undefined1 *)0x859f52;
    cVar1 = FUN_008218ec(0);
    if (cVar1 != '\0') {
      local_9 = '\0';
    }
  }
  if (local_9 != '\0') {
    puStack_30 = (undefined1 *)0x859f65;
    WaitMessage();
  }
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_00859f87;
  puStack_28 = (undefined1 *)0x859f7f;
  FUN_00804958((int *)&local_14,2);
  return;
}

