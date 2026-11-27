// 00813e88 FUN_00813e88 size=42

void FUN_00813e88(VARIANTARG *param_1,undefined4 param_2,VARIANTARG *param_3,LONG param_4,
                 IRecordInfo *param_5)

{
  if (((param_1->n1).n2.vt & 0xbfe8) != 0) {
    FUN_0080fb04(param_1,param_2,param_3);
  }
  (param_1->n1).n2.n3.lVal = param_4;
  (param_1->n1).n2.n3.brecVal.pRecInfo = param_5;
  (param_1->n1).n2.vt = 6;
  return;
}

