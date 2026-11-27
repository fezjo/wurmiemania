// 00813dcc FUN_00813dcc size=31

void FUN_00813dcc(VARIANTARG *param_1,undefined4 param_2,VARIANTARG *param_3)

{
  if (((param_1->n1).n2.vt & 0xbfe8) != 0) {
    FUN_0080fb04(param_1,param_2,param_3);
  }
  (param_1->n1).n2.vt = 0x10;
  (param_1->n1).n2.n3.bVal = (BYTE)param_2;
  return;
}

