// 0087dcb4 FUN_0087dcb4 size=249

void FUN_0087dcb4(int *param_1,undefined4 param_2,undefined4 param_3,float param_4)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined4 uStack_6c;
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  float local_5c [4];
  float local_4c [16];
  float local_c;
  int *local_8;
  
  puStack_64 = (undefined1 *)(local_4c + 0x12);
  if (param_4 != *(float *)(param_1[0x1c] + 0x1c)) {
    local_8 = param_1;
    if ((*(byte *)(param_1 + 7) & 1) == 0) {
      *(undefined1 *)(param_1 + 0x1d) = 1;
      puStack_68 = &LAB_0087dd94;
      uStack_6c = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_6c;
      FUN_00861680();
      local_c = (float)in_ST0;
      FUN_008608fc((float *)(local_8[0x13] + 0x18),local_4c,extraout_ECX,local_c);
      iVar1 = local_8[0x13];
      FUN_00860d1c((float *)(iVar1 + 0x18),local_4c,local_5c);
      FUN_0086ccd4(iVar1,local_5c);
      FUN_0086cb7c((int *)local_8[0x13]);
      iVar1 = local_8[0x12];
      FUN_00860d1c((float *)(iVar1 + 0x18),local_4c,local_5c);
      FUN_0086ccd4(iVar1,local_5c);
      FUN_0086cb7c((int *)local_8[0x12]);
      FUN_0087e008(local_8);
      *in_FS_OFFSET = uStack_6c;
      *(undefined1 *)(local_8 + 0x1d) = 0;
      return;
    }
    puStack_64 = (undefined1 *)param_4;
    puStack_68 = (undefined1 *)0x87dda3;
    FUN_008616e8();
    *(float *)(local_8[0x1c] + 0x1c) = (float)in_ST0;
  }
  return;
}

