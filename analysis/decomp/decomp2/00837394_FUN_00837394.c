// 00837394 FUN_00837394 size=89

void FUN_00837394(int *param_1,undefined4 param_2)

{
  char cVar1;
  undefined4 *puVar2;
  HWND pHVar3;
  int local_c;
  undefined4 local_8;
  
  local_8 = param_2;
  puVar2 = (undefined4 *)FUN_0080273c(8);
  *puVar2 = local_8;
  pHVar3 = FUN_0083736c();
  puVar2[1] = pHVar3;
  cVar1 = FUN_00837338(param_1,(int)pHVar3,&local_c);
  if (cVar1 == '\0') {
    FUN_00819188(param_1,(int)puVar2);
  }
  else {
    FUN_008193b0(param_1,local_c,(int)puVar2);
  }
  return;
}

