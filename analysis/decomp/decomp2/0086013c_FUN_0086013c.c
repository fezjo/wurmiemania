// 0086013c FUN_0086013c size=135

void FUN_0086013c(int param_1,int param_2,int param_3,int param_4,float param_5)

{
  int iVar1;
  int local_8;
  
  if (DAT_008c33d0 == '\x01') {
    FUN_00860080();
  }
  else if (-1 < param_3 + -1) {
    iVar1 = 0;
    local_8 = param_3;
    do {
      *(float *)(param_4 + iVar1 * 0xc) =
           (*(float *)(param_2 + iVar1 * 0xc) - *(float *)(param_1 + iVar1 * 0xc)) * param_5 +
           *(float *)(param_1 + iVar1 * 0xc);
      *(float *)(param_4 + 4 + iVar1 * 0xc) =
           (*(float *)(param_2 + 4 + iVar1 * 0xc) - *(float *)(param_1 + 4 + iVar1 * 0xc)) * param_5
           + *(float *)(param_1 + 4 + iVar1 * 0xc);
      *(float *)(param_4 + 8 + iVar1 * 0xc) =
           (*(float *)(param_2 + 8 + iVar1 * 0xc) - *(float *)(param_1 + 8 + iVar1 * 0xc)) * param_5
           + *(float *)(param_1 + 8 + iVar1 * 0xc);
      iVar1 = iVar1 + 1;
      local_8 = local_8 + -1;
    } while (local_8 != 0);
  }
  return;
}

