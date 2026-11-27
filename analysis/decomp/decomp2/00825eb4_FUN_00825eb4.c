// 00825eb4 FUN_00825eb4 size=121

void FUN_00825eb4(int param_1)

{
  HGDIOBJ pvVar1;
  undefined4 uVar2;
  uint uVar3;
  COLORREF color;
  
  pvVar1 = (HGDIOBJ)FUN_00825648(*(int *)(param_1 + 0x14));
  UnrealizeObject(pvVar1);
  pvVar1 = (HGDIOBJ)FUN_00825648(*(int *)(param_1 + 0x14));
  SelectObject(*(HDC *)(param_1 + 4),pvVar1);
  uVar2 = FUN_00825728(*(int *)(param_1 + 0x14));
  if ((char)uVar2 == '\0') {
    uVar3 = FUN_0082560c(*(int *)(param_1 + 0x14));
    color = FUN_00824988(uVar3);
    SetBkColor(*(HDC *)(param_1 + 4),color);
    SetBkMode(*(HDC *)(param_1 + 4),2);
    return;
  }
  uVar3 = FUN_0082560c(*(int *)(param_1 + 0x14));
  uVar3 = FUN_00824988(uVar3);
  SetBkColor(*(HDC *)(param_1 + 4),~uVar3);
  SetBkMode(*(HDC *)(param_1 + 4),1);
  return;
}

