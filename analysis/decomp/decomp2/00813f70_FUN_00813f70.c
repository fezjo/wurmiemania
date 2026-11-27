// 00813f70 FUN_00813f70 size=54

void FUN_00813f70(VARIANTARG *param_1,int param_2,VARIANTARG *param_3)

{
  if (((param_1->n1).n2.vt & 0xbfe8) != 0) {
    FUN_0080fb04(param_1,param_2,param_3);
  }
  (param_1->n1).n2.n3.lVal = 0;
  (param_1->n1).n2.vt = 8;
  FUN_0080523c(param_2,1,0x7fffffff,(BSTR)&(param_1->n1).n2.n3.lVal);
  return;
}

