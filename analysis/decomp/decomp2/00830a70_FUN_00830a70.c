// 00830a70 FUN_00830a70 size=177

void FUN_00830a70(int *param_1)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_2c;
  tagRECT local_1c;
  undefined1 local_9;
  int *local_8;
  
  local_8 = param_1;
  if ((*(byte *)(param_1 + 7) & 0x10) != 0) {
    piVar1 = (int *)param_1[0x58];
    FUN_00825410((int *)piVar1[4],1);
    FUN_00825730((int *)piVar1[5],'\x01');
    uStackY_2c = 0x830ab9;
    FUN_00825a80(piVar1,0,0,local_8[0x13],local_8[0x12]);
  }
  local_9 = (undefined1)local_8[0x5f];
  *(undefined1 *)(local_8 + 0x5f) = 1;
  uStackY_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_2c;
  piVar1 = (int *)local_8[0x58];
  FUN_00830944(local_8,&local_1c);
  FUN_00825ac8(piVar1,&local_1c,*(int **)(local_8[0x5a] + 0xc));
  *in_FS_OFFSET = uStackY_2c;
  *(undefined1 *)(local_8 + 0x5f) = local_9;
  return;
}

