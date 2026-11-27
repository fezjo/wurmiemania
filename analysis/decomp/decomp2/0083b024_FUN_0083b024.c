// 0083b024 FUN_0083b024 size=46

uint FUN_0083b024(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 local_8;
  undefined3 uStack_7;
  
  _local_8 = CONCAT31((int3)((uint)param_3 >> 8),1);
  if (*(short *)(param_1 + 0xc2) != 0) {
    param_1 = (**(code **)(param_1 + 0xc0))
                        (*(undefined4 *)(param_1 + 0xc4),param_1,param_2,&local_8,param_3);
  }
  return CONCAT31((int3)((uint)param_1 >> 8),local_8);
}

