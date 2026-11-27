// 0084da64 FUN_0084da64 size=42

void FUN_0084da64(int *param_1,int *param_2)

{
  int iVar1;
  
  if (*(char *)((int)param_1 + 0x41) != '\0') {
    iVar1 = FUN_00803d34(param_2,(int)PTR_LAB_00835f54);
    FUN_0084da18(param_1,*(char *)(iVar1 + 0x5f));
    *(undefined1 *)((int)param_1 + 0x41) = 1;
  }
  return;
}

