// 00822464 FUN_00822464 size=26

undefined4 FUN_00822464(int param_1)

{
  undefined4 uVar1;
  
  if (*(short *)(param_1 + 0x42) == 0) {
    return 0;
  }
  uVar1 = (**(code **)(param_1 + 0x40))(*(undefined4 *)(param_1 + 0x44),param_1);
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

