// 008285ec FUN_008285ec size=192

void FUN_008285ec(int param_1,int *param_2)

{
  int iVar1;
  HENHMETAFILE pHVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  undefined4 local_6c [6];
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  UINT local_3c;
  BYTE *local_8;
  
  puStack_7c = (undefined1 *)0x828600;
  FUN_00828558(param_1);
  puStack_7c = (undefined1 *)0x82860f;
  FUN_0081ba78(param_2,local_6c,100);
  if (local_44 != 0x464d4520) {
    puStack_7c = (undefined1 *)0x82861d;
    FUN_00825fd8();
  }
  puStack_7c = (undefined1 *)0x828625;
  local_8 = (BYTE *)FUN_0080273c(local_3c);
  iVar1 = *(int *)(param_1 + 0x28);
  puStack_80 = &LAB_008286ac;
  uStack_84 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_84;
  puStack_7c = (undefined1 *)(local_6c + 0x1a);
  FUN_00802944(local_6c,(undefined4 *)local_8,100);
  FUN_0081ba78(param_2,local_8 + 100,local_3c - 100);
  pHVar2 = SetEnhMetaFileBits(local_3c,local_8);
  *(HENHMETAFILE *)(iVar1 + 8) = pHVar2;
  if (pHVar2 == (HENHMETAFILE)0x0) {
    FUN_00825fd8();
  }
  *(undefined2 *)(iVar1 + 0x18) = 0;
  *(int *)(iVar1 + 0xc) = local_4c - local_54;
  *(int *)(iVar1 + 0x10) = local_48 - local_50;
  *(undefined1 *)(param_1 + 0x2c) = 1;
  *in_FS_OFFSET = uStack_84;
  puStack_7c = &LAB_008286b3;
  puStack_80 = (undefined1 *)0x8286ab;
  FUN_0080275c((int)local_8);
  return;
}

