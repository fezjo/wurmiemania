// 00815fa0 FUN_00815fa0 size=62

void FUN_00815fa0(int *param_1,int param_2,VARIANTARG *param_3)

{
  code *pcVar1;
  VARIANTARG *pVVar2;
  
  pVVar2 = *(VARIANTARG **)(param_2 + 0x10);
  if (*(VARIANTARG **)(param_2 + 0x10) == (VARIANTARG *)0x80000000) {
    pVVar2 = param_3;
  }
  pcVar1 = *(code **)(param_2 + 4);
  if (*(byte *)(param_2 + 7) == 0xff) {
    FUN_00815f8c(param_3,(VARIANTARG *)(((uint)pcVar1 & 0xffffff) + (int)param_1),param_3);
    return;
  }
  if (*(byte *)(param_2 + 7) < 0xfe) {
    (*pcVar1)(param_1,pVVar2);
    return;
  }
  (**(code **)((int)(short)pcVar1 + *param_1))();
  return;
}

