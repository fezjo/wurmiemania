// 00813dec FUN_00813dec size=32

void FUN_00813dec(VARIANTARG *param_1,undefined4 param_2,VARIANTARG *param_3)

{
  if (((param_1->n1).n2.vt & 0xbfe8) != 0) {
    FUN_0080fb04(param_1,param_2,param_3);
  }
  (param_1->n1).n2.vt = 2;
  (param_1->n1).n2.n3.iVal = (SHORT)param_2;
  return;
}

