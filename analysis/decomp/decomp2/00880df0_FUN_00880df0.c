// 00880df0 FUN_00880df0 size=67

void FUN_00880df0(int param_1,int param_2)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x44) != 0) {
    iVar1 = FUN_00868d28(*(int *)(param_1 + 0x44),param_2);
    if (-1 < iVar1) {
      if (*(int *)(*(int *)(param_1 + 0x44) + 0xc) == 1) {
        FUN_0080de98((undefined4 *)(param_1 + 0x44));
        *(undefined4 *)(param_1 + 0x3c) = 0;
      }
      else {
        FUN_00868c9c(*(int *)(param_1 + 0x44),iVar1);
        iVar1 = FUN_00868d20(*(int *)(param_1 + 0x44),0);
        *(undefined4 *)(param_1 + 0x3c) = *(undefined4 *)(iVar1 + 0x20);
      }
    }
  }
  return;
}

