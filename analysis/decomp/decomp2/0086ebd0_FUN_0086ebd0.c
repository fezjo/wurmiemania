// 0086ebd0 FUN_0086ebd0 size=258

void FUN_0086ebd0(int param_1,int param_2,int *param_3,int param_4,int *param_5,int *param_6,
                 int *param_7)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = param_2 + -0x404;
  if (param_4 != *(int *)(param_1 + 0x84 + iVar2 * 4)) {
    glMateriali();
    *(int *)(param_1 + 0x84 + iVar2 * 4) = param_4;
  }
  uVar1 = FUN_00860654((int *)(param_1 + 4 + iVar2 * 0x40),param_3);
  if ((char)uVar1 == '\0') {
    glMaterialfv();
    FUN_0085f9e4((undefined4 *)(param_1 + 4 + iVar2 * 0x40),param_3);
  }
  uVar1 = FUN_00860654((int *)(param_1 + 0x14 + iVar2 * 0x40),param_7);
  if ((char)uVar1 == '\0') {
    glMaterialfv();
    FUN_0085f9e4((undefined4 *)(param_1 + 0x14 + iVar2 * 0x40),param_7);
  }
  uVar1 = FUN_00860610((int *)(param_1 + 0x24 + iVar2 * 0x40),param_6);
  if ((char)uVar1 == '\0') {
    glMaterialfv();
    FUN_0085f9e4((undefined4 *)(param_1 + 0x24 + iVar2 * 0x40),param_6);
  }
  uVar1 = FUN_00860654((int *)(param_1 + 0x34 + iVar2 * 0x40),param_5);
  if ((char)uVar1 == '\0') {
    glMaterialfv();
    FUN_0085f9e4((undefined4 *)(param_1 + 0x34 + iVar2 * 0x40),param_5);
  }
  return;
}

