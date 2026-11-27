// 00802c90 FUN_00802c90 size=31

DWORD FUN_00802c90(undefined4 *param_1)

{
  undefined4 uVar1;
  DWORD DVar2;
  
  *(undefined2 *)(param_1 + 1) = 0xd7b0;
  uVar1 = FUN_00802c80((HANDLE)*param_1);
  if ((char)uVar1 == '\0') {
    DVar2 = GetLastError();
    return DVar2;
  }
  return 0;
}

