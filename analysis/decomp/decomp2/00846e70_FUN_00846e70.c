// 00846e70 FUN_00846e70 size=55

void FUN_00846e70(int param_1,HIMAGELIST param_2)

{
  int local_c;
  int local_8;
  
  local_8 = *(int *)(param_1 + 0x34);
  local_c = *(int *)(param_1 + 0x30);
  ImageList_GetIconSize(param_2,&local_8,&local_c);
  *(int *)(param_1 + 0x34) = local_8;
  *(int *)(param_1 + 0x30) = local_c;
  FUN_00846dac(param_1);
  return;
}

