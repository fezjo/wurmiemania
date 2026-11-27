// 00813fa8 FUN_00813fa8 size=43

void FUN_00813fa8(VARIANTARG *param_1,int *param_2,VARIANTARG *param_3)

{
  if (((param_1->n1).n2.vt & 0xbfe8) != 0) {
    FUN_0080fb04(param_1,param_2,param_3);
  }
  (param_1->n1).n2.n3.lVal = 0;
  (param_1->n1).n2.vt = 0xd;
  FUN_008062ec(&(param_1->n1).n2.n3.lVal,param_2);
  return;
}

