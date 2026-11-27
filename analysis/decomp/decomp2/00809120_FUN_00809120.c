// 00809120 FUN_00809120 size=24

bool FUN_00809120(undefined *param_1)

{
  LPCSTR lpFileName;
  BOOL BVar1;
  
  lpFileName = FUN_00804df4(param_1);
  BVar1 = DeleteFileA(lpFileName);
  return (bool)('\x01' - (BVar1 == 0));
}

