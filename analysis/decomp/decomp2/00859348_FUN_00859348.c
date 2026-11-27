// 00859348 FUN_00859348 size=78

bool FUN_00859348(int param_1,LPMSG param_2)

{
  int iVar1;
  BOOL BVar2;
  bool bVar3;
  
  bVar3 = false;
  iVar1 = *(int *)(param_1 + 0x44);
  if ((((iVar1 != 0) && (*(char *)(iVar1 + 0x22f) == '\x02')) &&
      (*(int *)(DAT_008c5be0 + 0x6c) != 0)) &&
     (*(char *)(*(int *)(DAT_008c5be0 + 0x6c) + 0x22f) == '\x01')) {
    BVar2 = TranslateMDISysAccel(*(HWND *)(iVar1 + 0x254),param_2);
    bVar3 = BVar2 != 0;
  }
  return bVar3;
}

