// 008691fc FUN_008691fc size=23

uint FUN_008691fc(int param_1,undefined4 param_2,uint param_3)

{
  undefined4 uVar1;
  uint uStack_8;
  
  uStack_8 = param_3;
  uVar1 = (**(code **)(**(int **)(param_1 + 4) + 0xc))(*(int **)(param_1 + 4),&uStack_8,1);
  return CONCAT31((int3)((uint)uVar1 >> 8),(undefined1)uStack_8);
}

