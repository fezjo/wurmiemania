// 008523ac FUN_008523ac size=60

void FUN_008523ac(int *param_1)

{
  int *piVar1;
  char cVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  
  FUN_0083c15c(param_1);
  piVar1 = (int *)param_1[0x88];
  if (piVar1 != (int *)0x0) {
    param_1[0x88] = 0;
    cVar2 = FUN_00803d80(piVar1,extraout_EDX,extraout_ECX);
    if (cVar2 != '\0') {
      FUN_00854654(param_1,piVar1,extraout_ECX_00);
    }
  }
  return;
}

