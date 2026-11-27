// 008202ac FUN_008202ac size=64

undefined4 FUN_008202ac(int param_1,int param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  
  if ((((param_1 == 0) || (*(int *)(param_4 + -0x14) != *(int *)(param_1 + 4))) || (param_2 == 0))
     || ((*(int *)(param_4 + -0x18) != *(int *)(param_2 + 4) ||
         (uVar1 = FUN_008089d4(*(char **)(param_1 + 8),*(char **)(param_2 + 8)), (char)uVar1 == '\0'
         )))) {
    return 0;
  }
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

