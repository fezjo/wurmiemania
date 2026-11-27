// 00805030 FUN_00805030 size=13

void FUN_00805030(undefined4 *param_1,undefined4 param_2)

{
  BSTR bstrString;
  
  LOCK();
  bstrString = (BSTR)*param_1;
  *param_1 = param_2;
  UNLOCK();
  if (bstrString != (BSTR)0x0) {
    SysFreeString(bstrString);
  }
  return;
}

