// 00822480 FUN_00822480 size=26

undefined4 FUN_00822480(int param_1)

{
  undefined4 uVar1;
  
  if (*(short *)(param_1 + 0x4a) == 0) {
    return 0;
  }
  uVar1 = (**(code **)(param_1 + 0x48))(*(undefined4 *)(param_1 + 0x4c),param_1);
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

