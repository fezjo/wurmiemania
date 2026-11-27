// 0080fb80 FUN_0080fb80 size=19

void FUN_0080fb80(VARIANTARG *param_1,undefined4 param_2,VARIANTARG *param_3)

{
  if (((param_1->n1).n2.vt & 0xbfe8) == 0) {
    (param_1->n1).n2.vt = 0;
    return;
  }
  FUN_0080fb04(param_1,param_2,param_3);
  return;
}

