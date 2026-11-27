// 00828be4 FUN_00828be4 size=130

void FUN_00828be4(int param_1,int *param_2)

{
  UINT nSize;
  LPBYTE lpData;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_ac [128];
  undefined4 uVar1;
  
  if (*(int *)(param_1 + 0x28) != 0) {
    nSize = GetEnhMetaFileBits(*(HENHMETAFILE *)(*(int *)(param_1 + 0x28) + 8),0,(LPBYTE)0x0);
    if (nSize != 0) {
      lpData = (LPBYTE)FUN_0080273c(nSize);
      uVar1 = *in_FS_OFFSET;
      *in_FS_OFFSET = auStackY_ac + 0x8c;
      GetEnhMetaFileBits(*(HENHMETAFILE *)(*(int *)(param_1 + 0x28) + 8),nSize,lpData);
      FUN_0081bab0(param_2,lpData,nSize);
      *in_FS_OFFSET = uVar1;
      FUN_0080275c((int)lpData);
      return;
    }
  }
  return;
}

