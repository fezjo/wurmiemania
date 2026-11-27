// 008470dc FUN_008470dc size=33

int FUN_008470dc(int *param_1)

{
  bool bVar1;
  HIMAGELIST himl;
  int iVar2;
  
  bVar1 = FUN_00846d98((int)param_1);
  if (bVar1) {
    himl = (HIMAGELIST)FUN_00846ed4(param_1);
    iVar2 = ImageList_GetImageCount(himl);
    return iVar2;
  }
  return 0;
}

