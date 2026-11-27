// 008658b4 FUN_008658b4 size=363

void FUN_008658b4(char *param_1,uint *param_2,uint *param_3)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  byte *local_18;
  byte *local_14;
  uint *local_10;
  uint *local_c;
  undefined4 local_8;
  
  local_18 = (byte *)0x0;
  local_14 = (byte *)0x0;
  puStack_28 = (undefined1 *)0x8658d6;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_00804de4((int)param_1);
  puStack_2c = &LAB_00865a37;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  puStack_38 = &LAB_008659fc;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  iVar2 = FUN_00804f38(".",local_8);
  if ((((iVar2 < 2) || (iVar3 = FUN_00804bf4((int)local_8), iVar3 <= iVar2)) ||
      (9 < (byte)(local_8[iVar2 + -2] - 0x30U))) || (9 < (byte)(local_8[iVar2] - 0x30U))) {
    FUN_0080c38c();
  }
  else {
    do {
      iVar3 = iVar2 + -1;
      if (iVar3 < 1) break;
      iVar5 = iVar2 + -2;
      iVar2 = iVar3;
    } while ((byte)(local_8[iVar5] - 0x30U) < 10);
    FUN_00804e94(&local_8,1,iVar3);
    iVar2 = FUN_00804f38(".",local_8);
    do {
      iVar5 = iVar2 + 1;
      iVar3 = FUN_00804bf4((int)local_8);
      if (iVar3 < iVar5) break;
      pcVar1 = local_8 + iVar2;
      iVar2 = iVar5;
    } while ((byte)(*pcVar1 - 0x30U) < 10);
    FUN_00804e94(&local_8,iVar5,0xff);
    iVar2 = FUN_00804f38(".",local_8);
    FUN_00804e54((int)local_8,1,iVar2 - 1,(int *)&local_14);
    uVar4 = FUN_00808d44(local_14);
    *local_c = uVar4;
    FUN_00804e54((int)local_8,iVar2 + 1,0xff,(int *)&local_18);
    uVar4 = FUN_00808d44(local_18);
    *local_10 = uVar4;
  }
  *in_FS_OFFSET = uStack_3c;
  *in_FS_OFFSET = local_30;
  puStack_28 = &LAB_00865a3e;
  puStack_2c = (undefined1 *)0x865a2e;
  FUN_00804958((int *)&local_18,2);
  puStack_2c = (undefined1 *)0x865a36;
  FUN_00804934(&local_8);
  return;
}

