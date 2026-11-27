// 00819168 FUN_00819168 size=32

void FUN_00819168(int *param_1,char param_2)

{
  int *piVar1;
  char extraout_DL;
  
  piVar1 = FUN_00803f50(param_1,param_2);
  (**(code **)(*piVar1 + 8))();
  if ('\0' < extraout_DL) {
    FUN_00803f38(piVar1);
  }
  return;
}

