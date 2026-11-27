// 00805018 FUN_00805018 size=28

void FUN_00805018(UINT param_1)

{
  BSTR pOVar1;
  
  if (param_1 != 0) {
    pOVar1 = SysAllocStringLen((OLECHAR *)0x0,param_1);
    if (pOVar1 == (BSTR)0x0) {
      FUN_00802898(1);
      return;
    }
  }
  return;
}

