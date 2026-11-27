// 0085c268 FUN_0085c268 size=79

void FUN_0085c268(int param_1,uint param_2,undefined4 *param_3,int param_4)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  
  puVar1 = (undefined4 *)(param_1 + (param_2 & 0x7f) * 0xc);
  FUN_0080315c(puVar1,0xc,0);
  iVar2 = 0;
  if (-1 < param_4) {
    iVar3 = param_4 + 1;
    do {
      if (2 < iVar2) {
        return;
      }
      puVar1[iVar2] = *param_3;
      iVar2 = iVar2 + 1;
      param_3 = param_3 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  return;
}

