// 008471d0 FUN_008471d0 size=39

int FUN_008471d0(int *param_1)

{
  bool bVar1;
  HIMAGELIST himl;
  COLORREF CVar2;
  int iVar3;
  
  bVar1 = FUN_00846d98((int)param_1);
  if (bVar1) {
    himl = (HIMAGELIST)FUN_00846ed4(param_1);
    CVar2 = ImageList_GetBkColor(himl);
    iVar3 = FUN_00846c08(CVar2);
    return iVar3;
  }
  return param_1[0x11];
}

