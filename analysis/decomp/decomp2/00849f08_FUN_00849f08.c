// 00849f08 FUN_00849f08 size=206

void FUN_00849f08(int *param_1)

{
  HMENU pHVar1;
  int iVar2;
  UINT UVar3;
  undefined4 uVar4;
  UINT uPosition;
  bool bVar5;
  UINT uFlags;
  
  if ((*(byte *)(param_1 + 7) & 8) != 0) {
    return;
  }
  if ((*(byte *)(param_1 + 7) & 2) != 0) {
    *(undefined1 *)(param_1 + 0x1d) = 1;
    return;
  }
  if ((int *)param_1[0x1b] != (int *)0x0) {
    FUN_00849f08((int *)param_1[0x1b]);
    return;
  }
  pHVar1 = (HMENU)FUN_0084a038((int)param_1);
  iVar2 = GetMenuItemCount(pHVar1);
  bVar5 = iVar2 == 0;
  for (; 0 < iVar2; iVar2 = iVar2 + -1) {
    uFlags = 0x400;
    uPosition = iVar2 - 1;
    UVar3 = uPosition;
    pHVar1 = (HMENU)FUN_0084a038((int)param_1);
    UVar3 = GetMenuState(pHVar1,UVar3,uFlags);
    if ((UVar3 & 4) == 0) {
      UVar3 = 0x400;
      pHVar1 = (HMENU)FUN_0084a038((int)param_1);
      RemoveMenu(pHVar1,uPosition,UVar3);
      bVar5 = true;
    }
  }
  if (!bVar5) {
    return;
  }
  if ((param_1[0x19] == 0) &&
     (uVar4 = FUN_00803d10((int *)param_1[0x1c],(int)PTR_PTR_00848a1c), (char)uVar4 != '\0')) {
    pHVar1 = (HMENU)FUN_0084a038((int)param_1);
    iVar2 = GetMenuItemCount(pHVar1);
    if (iVar2 == 0) {
      DestroyMenu((HMENU)param_1[0xd]);
      param_1[0xd] = 0;
      goto LAB_00849fc8;
    }
  }
  FUN_00849dc8((int)param_1);
LAB_00849fc8:
  (**(code **)(*param_1 + 0x3c))(param_1,0);
  return;
}

