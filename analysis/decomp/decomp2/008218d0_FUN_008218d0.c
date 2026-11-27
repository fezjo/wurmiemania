// 008218d0 FUN_008218d0 size=26

void FUN_008218d0(DWORD param_1)

{
  DWORD DVar1;
  
  DVar1 = WaitForSingleObject(DAT_008c5850,param_1);
  if (DVar1 == 0) {
    FUN_008218c4();
  }
  return;
}

