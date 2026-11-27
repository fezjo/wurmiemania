// 00837220 FUN_00837220 size=56

void FUN_00837220(undefined4 *param_1,int *param_2)

{
  PCNZCH pCVar1;
  
  pCVar1 = FUN_0080d05c(&DAT_00837260,(undefined *)param_1);
  if (pCVar1 == (PCNZCH)0x0) {
    FUN_00804988(param_2,param_1);
  }
  else {
    FUN_00804e54((int)param_1,(int)(pCVar1 + 1),0x7fffffff,param_2);
  }
  return;
}

