// 00804554 FUN_00804554 size=29

void FUN_00804554(void)

{
  int iVar1;
  int unaff_EBP;
  int *in_FS_OFFSET;
  
  DAT_008c5638 = (int *)(unaff_EBP + -0xc);
  iVar1 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)DAT_008c5638;
  *DAT_008c5638 = iVar1;
  *(undefined1 **)(unaff_EBP + -8) = &LAB_008044b4;
  *(int *)(unaff_EBP + -4) = unaff_EBP;
  return;
}

