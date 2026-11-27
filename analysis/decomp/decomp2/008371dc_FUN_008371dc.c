// 008371dc FUN_008371dc size=56

void FUN_008371dc(undefined4 *param_1,int *param_2)

{
  PCNZCH pCVar1;
  
  pCVar1 = FUN_0080d05c(&DAT_0083721c,(undefined *)param_1);
  if (pCVar1 == (PCNZCH)0x0) {
    FUN_00804988(param_2,param_1);
  }
  else {
    FUN_00804e54((int)param_1,1,(uint)(pCVar1 + -1),param_2);
  }
  return;
}

