// 0087d0e4 FUN_0087d0e4 size=31

undefined4 FUN_0087d0e4(int param_1,int param_2)

{
  undefined4 uVar1;
  
  if (*(int *)(param_1 + 0x60) == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = FUN_00868d20(*(int *)(param_1 + 0x60),param_2);
  }
  return uVar1;
}

