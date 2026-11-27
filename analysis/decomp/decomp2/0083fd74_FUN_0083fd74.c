// 0083fd74 FUN_0083fd74 size=72

void FUN_0083fd74(int *param_1)

{
  char cVar1;
  bool bVar2;
  
  cVar1 = (**(code **)(*param_1 + 0x50))();
  if ((cVar1 == '\0') && (param_1[0xc] != 0)) {
    FUN_0083d378(param_1,'\0');
  }
  bVar2 = FUN_00840b60((int)param_1);
  if ((bVar2) && ((*(byte *)(param_1 + 7) & 0x10) == 0)) {
    cVar1 = (**(code **)(*param_1 + 0x50))();
    EnableWindow((HWND)param_1[0x60],-(uint)(cVar1 != '\0'));
  }
  return;
}

