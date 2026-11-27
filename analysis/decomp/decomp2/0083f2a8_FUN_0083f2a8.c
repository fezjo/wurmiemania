// 0083f2a8 FUN_0083f2a8 size=88

undefined1 FUN_0083f2a8(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  char local_10;
  undefined3 uStack_f;
  
  _local_10 = CONCAT31((int3)((uint)param_3 >> 8),1);
  if (*(short *)(param_1 + 0x1f2) != 0) {
    (**(code **)(param_1 + 0x1f0))(*(undefined4 *)(param_1 + 500),param_1,param_3,&local_10,param_2)
    ;
  }
  if ((local_10 == '\0') || (iVar1 = FUN_0083b254(param_1,0xb039,param_2,param_3), iVar1 != 0)) {
    return 0;
  }
  return 1;
}

