// 008281b4 FUN_008281b4 size=21

undefined4 FUN_008281b4(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (*(int **)(param_1 + 0xc) != (int *)0x0) {
    uVar1 = (**(code **)(**(int **)(param_1 + 0xc) + 0x20))();
  }
  return uVar1;
}

