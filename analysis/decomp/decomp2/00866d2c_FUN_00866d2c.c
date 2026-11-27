// 00866d2c FUN_00866d2c size=201

void FUN_00866d2c(void)

{
  char *pcVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar2;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar3;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined4 extraout_EDX_05;
  undefined4 extraout_EDX_06;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = (undefined1 *)((int)register0x00000010 + -4);
  puVar4 = (undefined1 *)((int)register0x00000010 + -4);
  puVar5 = (undefined1 *)((int)register0x00000010 + -4);
  puVar6 = (undefined1 *)((int)register0x00000010 + -4);
  puVar7 = (undefined1 *)((int)register0x00000010 + -4);
  puVar8 = (undefined1 *)((int)register0x00000010 + -4);
  puVar9 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_10 = &LAB_00866df5;
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  if (DAT_008c7fe8 == (code *)0x0) {
    FUN_00804934(&local_8);
    uVar2 = extraout_ECX_00;
    uVar3 = extraout_EDX_00;
  }
  else {
    puStack_c = (undefined1 *)((int)register0x00000010 + -4);
    wglGetCurrentDC();
    pcVar1 = (char *)(*DAT_008c7fe8)();
    FUN_00804b2c(&local_8,pcVar1);
    uVar2 = extraout_ECX;
    uVar3 = extraout_EDX;
  }
  DAT_008c7f4f = FUN_00866d10("WGL_ARB_multisample",uVar3,uVar2,(int)register0x00000010 + -4);
  DAT_008c7f4e = FUN_00866d10("WGL_EXT_swap_control",extraout_EDX_01,puVar4,
                              (int)register0x00000010 + -4);
  DAT_008c7f53 = FUN_00866d10("WGL_ARB_buffer_region",extraout_EDX_02,puVar5,
                              (int)register0x00000010 + -4);
  DAT_008c7f50 = FUN_00866d10("WGL_ARB_extensions_string",extraout_EDX_03,puVar6,
                              (int)register0x00000010 + -4);
  DAT_008c7f52 = FUN_00866d10("WGL_ARB_pbuffer ",extraout_EDX_04,puVar7,(int)register0x00000010 + -4
                             );
  DAT_008c7f51 = FUN_00866d10("WGL_ARB_pixel_format",extraout_EDX_05,puVar8,
                              (int)register0x00000010 + -4);
  DAT_008c7f54 = FUN_00866d10("WGL_ATI_pixel_format_float",extraout_EDX_06,puVar9,
                              (int)register0x00000010 + -4);
  *in_FS_OFFSET = uStack_14;
  puStack_c = &LAB_00866dfc;
  puStack_10 = (undefined1 *)0x866df4;
  FUN_00804934(&local_8);
  return;
}

