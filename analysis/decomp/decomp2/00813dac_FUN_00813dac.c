// 00813dac FUN_00813dac size=31

void FUN_00813dac(VARIANTARG *param_1,LONG param_2,VARIANTARG *param_3)

{
  if (((param_1->n1).n2.vt & 0xbfe8) != 0) {
    FUN_0080fb04(param_1,param_2,param_3);
  }
  (param_1->n1).n2.vt = 0x13;
  (param_1->n1).n2.n3.lVal = param_2;
  return;
}

