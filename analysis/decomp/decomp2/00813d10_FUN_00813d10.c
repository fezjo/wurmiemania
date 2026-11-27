// 00813d10 FUN_00813d10 size=60

void FUN_00813d10(VARIANTARG *param_1,LONG param_2,VARIANTARG *param_3)

{
  if (((param_1->n1).n2.vt & 0xbfe8) != 0) {
    FUN_0080fb04(param_1,param_2,param_3);
  }
  if (DAT_008c2358 == '\0') {
    (param_1->n1).n2.vt = 3;
  }
  else {
    (param_1->n1).n2.vt = *(VARTYPE *)(&DAT_008c2384 + (char)param_3 * 2);
  }
  (param_1->n1).n2.n3.lVal = param_2;
  return;
}

