// 00876754 FUN_00876754 size=100

void FUN_00876754(int param_1,int param_2)

{
  int iVar1;
  undefined3 uVar2;
  
  if (*(char *)(param_1 + 0x22) == '\0') {
    iVar1 = *(int *)(param_2 + 0x5c);
    uVar2 = (undefined3)((uint)param_2 >> 8);
    if ((*(byte *)(iVar1 + 0x8e) & 0x10) == 0) {
      if ((*(byte *)(*(int *)(param_2 + 0x5c) + 0x8e) & 8) == 0) {
        FUN_0086eb18(iVar1,CONCAT31(uVar2,0x15));
      }
      else {
        FUN_0086eb18(iVar1,CONCAT31(uVar2,0x13));
      }
    }
    else {
      FUN_0086eb18(iVar1,CONCAT31(uVar2,0x14));
      glMatrixMode();
      glLoadIdentity();
      glMatrixMode();
    }
    FUN_008764a4(param_1);
  }
  return;
}

