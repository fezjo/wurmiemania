// 0081cb24 FUN_0081cb24 size=162

void FUN_0081cb24(int param_1,char *param_2)

{
  int *piVar1;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  if (DAT_008c5864 == 0) {
    return;
  }
  puStack_1c = (undefined1 *)0x81cb4a;
  piVar1 = (int *)FUN_00819724(DAT_008c5864);
  puStack_20 = &LAB_0081cbbf;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  iVar4 = piVar1[2] + -1;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  if (-1 < iVar4) {
    do {
      piVar2 = (int *)FUN_00819334(piVar1,iVar4);
      if ((param_1 == 0) || (piVar2[2] == param_1)) {
        if (param_2 != (char *)0x0) {
          uVar3 = FUN_008089d4(param_2,(char *)piVar2[4]);
          if ((char)uVar3 == '\0') goto LAB_0081cba1;
        }
        FUN_008191d4(piVar1,iVar4);
        FUN_00803b84(piVar2);
      }
LAB_0081cba1:
      iVar4 = iVar4 + -1;
    } while (iVar4 != -1);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = (undefined1 *)0x81cbc6;
  puStack_20 = (undefined1 *)0x81cbbe;
  FUN_00819788(DAT_008c5864);
  return;
}

