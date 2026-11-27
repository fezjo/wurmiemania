// 0080fea8 FUN_0080fea8 size=67

void FUN_0080fea8(VARIANTARG *param_1,VARIANTARG *param_2,VARIANTARG *param_3)

{
  WORD WVar1;
  
  if (param_1 != param_2) {
    if (((param_2->n1).n2.vt & 0xbfe8) == 0) {
      if (((param_1->n1).n2.vt & 0xbfe8) != 0) {
        FUN_0080fb04(param_1,param_2,param_3);
      }
      WVar1 = (param_2->n1).n2.wReserved1;
      (param_1->n1).n2.vt = (param_2->n1).n2.vt;
      (param_1->n1).n2.wReserved1 = WVar1;
      (param_1->n1).decVal.Hi32 = (param_2->n1).decVal.Hi32;
      (param_1->n1).n2.n3.lVal = (param_2->n1).n2.n3.lVal;
      (param_1->n1).n2.n3.brecVal.pRecInfo = (param_2->n1).n2.n3.brecVal.pRecInfo;
    }
    else {
      FUN_0080fdfc(param_1,param_2,param_3);
    }
  }
  return;
}

