// 00859484 FUN_00859484 size=105

undefined4 FUN_00859484(int param_1,undefined4 param_2,uint param_3)

{
  undefined1 uVar1;
  int iVar2;
  HWND hWnd;
  BOOL BVar3;
  undefined3 uVar4;
  undefined4 extraout_ECX;
  uint local_14;
  
  local_14 = param_3 & 0xffffff00;
  iVar2 = param_1;
  if (*(short *)(param_1 + 0x12a) != 0) {
    iVar2 = (**(code **)(param_1 + 0x128))(*(undefined4 *)(param_1 + 300),param_2,&local_14);
  }
  if ((char)local_14 == '\0') {
    if (*(int **)(param_1 + 0x44) != (int *)0x0) {
      hWnd = (HWND)FUN_00840888(*(int **)(param_1 + 0x44));
      BVar3 = IsWindowEnabled(hWnd);
      if (BVar3 != 0) {
        iVar2 = FUN_00803d80(*(int **)(param_1 + 0x44),param_2,extraout_ECX);
        if ((char)iVar2 != '\0') goto LAB_008594df;
      }
    }
    uVar1 = 0;
    uVar4 = 0;
  }
  else {
LAB_008594df:
    uVar4 = (undefined3)((uint)iVar2 >> 8);
    uVar1 = 1;
  }
  return CONCAT31(uVar4,uVar1);
}

