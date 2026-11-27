// 0087d6b0 FUN_0087d6b0 size=144

undefined4
FUN_0087d6b0(int *param_1,float *param_2,float *param_3,undefined4 *param_4,undefined4 *param_5)

{
  int iVar1;
  undefined4 uVar2;
  float10 in_ST0;
  undefined4 local_44 [4];
  float local_34 [4];
  float local_24 [4];
  float local_14 [4];
  
  FUN_0087d3d4((int)param_1,local_44);
  FUN_0085f9e4(local_34,local_44);
  FUN_0087d5f0(param_1);
  iVar1 = FUN_00861904(param_2,param_3,local_34,local_24,local_14,(float)in_ST0);
  if (iVar1 < 1) {
    uVar2 = 0;
  }
  else {
    uVar2 = CONCAT31((int3)((uint)param_1 >> 8),1);
    if (param_5 != (undefined4 *)0x0) {
      FUN_0085f9e4(param_5,local_14);
    }
    if (param_4 != (undefined4 *)0x0) {
      FUN_0085fc78(local_14,local_34);
      FUN_008603ac(local_14);
      FUN_0085f9e4(param_4,local_14);
    }
  }
  return uVar2;
}

