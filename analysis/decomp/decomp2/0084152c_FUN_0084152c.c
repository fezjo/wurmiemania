// 0084152c FUN_0084152c size=141

void FUN_0084152c(int *param_1,int param_2)

{
  LPRECT lprc;
  int iVar1;
  
  (**(code **)(*param_1 + -0x10))(param_1,param_2);
  lprc = *(LPRECT *)(param_2 + 8);
  InflateRect(lprc,-param_1[0x5b],-param_1[0x5b]);
  if (*(char *)((int)param_1 + 0x165) != '\0') {
    iVar1 = 0;
    if (*(char *)((int)param_1 + 0x163) != '\0') {
      iVar1 = param_1[0x5a];
    }
    if ((char)param_1[0x59] != '\0') {
      iVar1 = iVar1 + param_1[0x5a];
    }
    if ((*(byte *)((int)param_1 + 0x162) & 1) != 0) {
      lprc->left = lprc->left + iVar1;
    }
    if ((*(byte *)((int)param_1 + 0x162) & 2) != 0) {
      lprc->top = lprc->top + iVar1;
    }
    if ((*(byte *)((int)param_1 + 0x162) & 4) != 0) {
      lprc->right = lprc->right - iVar1;
    }
    if ((*(byte *)((int)param_1 + 0x162) & 8) != 0) {
      lprc->bottom = lprc->bottom - iVar1;
    }
  }
  return;
}

