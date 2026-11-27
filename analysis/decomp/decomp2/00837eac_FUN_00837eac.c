// 00837eac FUN_00837eac size=77

int * FUN_00837eac(POINT *param_1,int *param_2,char param_3,int *param_4)

{
  HWND pHVar1;
  int *piVar2;
  int iVar3;
  undefined4 extraout_EDX;
  
  if (param_3 == '\0') {
    pHVar1 = FUN_00837e80(param_1);
    *param_2 = (int)pHVar1;
    piVar2 = (int *)FUN_00837dc8((HWND)*param_2,CONCAT31((int3)((uint)extraout_EDX >> 8),5),
                                 DAT_008c5b5c,&param_1->x,0);
  }
  else {
    piVar2 = FUN_00837c0c(&param_1->x,param_4);
    if (piVar2 != (int *)0x0) {
      iVar3 = FUN_00840888(piVar2);
      *param_2 = iVar3;
    }
  }
  return piVar2;
}

