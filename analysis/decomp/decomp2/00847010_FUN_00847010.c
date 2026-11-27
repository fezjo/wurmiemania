// 00847010 FUN_00847010 size=146

void FUN_00847010(int *param_1,int *param_2,int *param_3)

{
  int *piVar1;
  int *piVar2;
  HBITMAP hbmMask;
  HBITMAP hbmImage;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  puStack_20 = (undefined1 *)0x84702b;
  piVar1 = FUN_00829cd0((int *)PTR_PTR_00823e9c,'\x01',param_3);
  puStack_24 = &LAB_008470bf;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_2c = (undefined1 *)0x847048;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  piVar2 = FUN_00829cd0((int *)PTR_PTR_00823e9c,'\x01',extraout_ECX);
  puStack_30 = &LAB_008470a2;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00846da0(param_1);
  hbmMask = (HBITMAP)FUN_00846ee4((int)param_1,param_3,piVar2);
  hbmImage = (HBITMAP)FUN_00846ee4((int)param_1,param_2,piVar1);
  ImageList_Add((HIMAGELIST)param_1[0xf],hbmImage,hbmMask);
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_008470a9;
  puStack_30 = (undefined1 *)0x8470a1;
  FUN_00803b84(piVar2);
  return;
}

