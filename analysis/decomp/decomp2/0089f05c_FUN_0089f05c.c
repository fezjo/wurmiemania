// 0089f05c FUN_0089f05c size=211

undefined1 FUN_0089f05c(int param_1)

{
  int iVar1;
  undefined1 local_9;
  
  local_9 = 0;
  for (iVar1 = *(int *)(DAT_009054b0 + 4); iVar1 != 0; iVar1 = *(int *)(iVar1 + 4)) {
    if ((((((*(char *)(iVar1 + 0x30) != '\0') && (*(int *)(iVar1 + 8) < DAT_009054bc)) &&
          ((double)DAT_009054bc <
           (double)*(int *)(iVar1 + 8) + (double)*(int *)(iVar1 + 0x18) * *(double *)(iVar1 + 0x28))
          ) && ((*(int *)(iVar1 + 0xc) < DAT_009054c0 &&
                ((double)DAT_009054c0 <
                 (double)*(int *)(iVar1 + 0xc) +
                 (double)*(int *)(iVar1 + 0x1c) * *(double *)(iVar1 + 0x28))))) &&
        ((*(int *)(DAT_009054b0 + 0x10) == 1 ||
         ((*(int *)(DAT_009054b0 + 0x10) == 2 && (*(int *)(iVar1 + 0x34) == 2)))))) &&
       (*(int *)(iVar1 + 0x20) == param_1)) {
      local_9 = 1;
    }
  }
  return local_9;
}

