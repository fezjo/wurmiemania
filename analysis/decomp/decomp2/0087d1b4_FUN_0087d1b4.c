// 0087d1b4 FUN_0087d1b4 size=121

void FUN_0087d1b4(int param_1)

{
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  float fVar1;
  float local_14 [4];
  
  if ((*(byte *)(param_1 + 0x54) & 1) != 0) {
    fVar1 = *(float *)(*(int *)(param_1 + 0x50) + 0x18);
    FUN_0087d44c(param_1,local_14);
    FUN_008605e4(local_14,*(float **)(param_1 + 0x38),extraout_ECX,fVar1);
    FUN_008605e4((float *)(*(int *)(param_1 + 0x4c) + 0x18),
                 (float *)(*(int *)(param_1 + 0x38) + 0x10),extraout_ECX_00,
                 *(float *)(*(int *)(param_1 + 0x50) + 0x1c));
    FUN_008605e4((float *)(*(int *)(param_1 + 0x48) + 0x18),
                 (float *)(*(int *)(param_1 + 0x38) + 0x20),extraout_ECX_01,
                 *(float *)(*(int *)(param_1 + 0x50) + 0x20));
    FUN_0085f9e4((undefined4 *)(*(int *)(param_1 + 0x38) + 0x30),
                 (undefined4 *)(*(int *)(param_1 + 0x44) + 0x18));
    *(byte *)(param_1 + 0x54) = *(byte *)(param_1 + 0x54) & 0xfe;
    *(byte *)(param_1 + 0x54) = *(byte *)(param_1 + 0x54) | 2;
    *(byte *)(param_1 + 0x54) = *(byte *)(param_1 + 0x54) | 4;
  }
  return;
}

