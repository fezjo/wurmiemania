// 00839710 FUN_00839710 size=280

void FUN_00839710(int param_1)

{
  byte bVar1;
  bool bVar2;
  int iVar3;
  undefined1 auStack_18 [8];
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  if ((*(char *)(param_1 + 0x62) == '\0') && ((*(byte *)(param_1 + 0x1c) & 1) == 0)) {
    bVar1 = *(byte *)(param_1 + 0x61);
    if (DAT_00839828 == bVar1) {
      *(undefined4 *)(param_1 + 0x90) = 0;
      *(undefined4 *)(param_1 + 0x94) = 0;
    }
    else {
      if ((bVar1 & 4) == 0) {
        iVar3 = (int)*(uint *)(param_1 + 0x48) >> 1;
        if (iVar3 < 0) {
          iVar3 = iVar3 + (uint)((*(uint *)(param_1 + 0x48) & 1) != 0);
        }
        *(int *)(param_1 + 0x88) = iVar3 + *(int *)(param_1 + 0x40);
      }
      else if ((bVar1 & 1) == 0) {
        *(undefined4 *)(param_1 + 0x88) = *(undefined4 *)(param_1 + 0x40);
      }
      else {
        *(undefined4 *)(param_1 + 0x88) = *(undefined4 *)(param_1 + 0x48);
      }
      if ((bVar1 & 8) == 0) {
        iVar3 = (int)*(uint *)(param_1 + 0x4c) >> 1;
        if (iVar3 < 0) {
          iVar3 = iVar3 + (uint)((*(uint *)(param_1 + 0x4c) & 1) != 0);
        }
        *(int *)(param_1 + 0x8c) = iVar3 + *(int *)(param_1 + 0x44);
      }
      else if ((bVar1 & 2) == 0) {
        *(undefined4 *)(param_1 + 0x8c) = *(undefined4 *)(param_1 + 0x44);
      }
      else {
        *(undefined4 *)(param_1 + 0x8c) = *(undefined4 *)(param_1 + 0x4c);
      }
      iVar3 = *(int *)(param_1 + 0x30);
      if (iVar3 != 0) {
        if ((*(byte *)(iVar3 + 0x1c) & 2) == 0) {
          bVar2 = FUN_00840b60(iVar3);
          if (bVar2) {
            (**(code **)(**(int **)(param_1 + 0x30) + 0x44))(*(int **)(param_1 + 0x30),auStack_18);
            *(undefined4 *)(param_1 + 0x90) = uStack_10;
            *(undefined4 *)(param_1 + 0x94) = uStack_c;
          }
          else {
            *(undefined4 *)(param_1 + 0x90) = *(undefined4 *)(*(int *)(param_1 + 0x30) + 0x48);
            *(undefined4 *)(param_1 + 0x94) = *(undefined4 *)(*(int *)(param_1 + 0x30) + 0x4c);
          }
        }
        else if ((*(byte *)(param_1 + 0x1c) & 0x10) == 0) {
          *(undefined4 *)(param_1 + 0x90) = *(undefined4 *)(iVar3 + 0x1fa);
          *(undefined4 *)(param_1 + 0x94) = *(undefined4 *)(iVar3 + 0x1fe);
        }
      }
    }
  }
  return;
}

