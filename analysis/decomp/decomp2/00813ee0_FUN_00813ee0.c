// 00813ee0 FUN_00813ee0 size=38

void FUN_00813ee0(VARIANTARG *param_1,undefined4 param_2,VARIANTARG *param_3)

{
  if (((param_1->n1).n2.vt & 0xbfe8) != 0) {
    FUN_0080fb04(param_1,param_2,param_3);
  }
  (param_1->n1).n2.vt = 0xb;
  (param_1->n1).n2.n3.iVal = -(ushort)((char)param_2 != '\0');
  return;
}

