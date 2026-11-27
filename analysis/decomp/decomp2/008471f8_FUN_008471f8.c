// 008471f8 FUN_008471f8 size=468

void FUN_008471f8(int *param_1,int param_2,int *param_3,char param_4,UINT param_5,int param_6,
                 int param_7)

{
  bool bVar1;
  COLORREF CVar2;
  uint uVar3;
  COLORREF CVar4;
  HDC pHVar5;
  HIMAGELIST p_Var6;
  int *piVar7;
  int iVar8;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 uVar9;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 uVar10;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  int iVar11;
  int dx;
  int iVar12;
  int dy;
  RECT *pRVar13;
  UINT fStyle;
  RECT local_2c;
  undefined4 local_1c [4];
  HDC local_c;
  int local_8;
  
  local_8 = param_2;
  bVar1 = FUN_00846d98((int)param_1);
  if (bVar1) {
    if (param_4 == '\0') {
      uVar9 = extraout_ECX;
      uVar10 = extraout_EDX;
      if (param_1[0x15] == 0) {
        piVar7 = FUN_00829cd0((int *)PTR_PTR_00823e9c,'\x01',extraout_ECX);
        param_1[0x15] = (int)piVar7;
        FUN_0082b0f4(piVar7,CONCAT31((int3)((uint)extraout_EDX_00 >> 8),1),extraout_ECX_00);
        (**(code **)(*piVar7 + 0x40))(piVar7,param_1[0xd]);
        (**(code **)(*piVar7 + 0x34))(piVar7,param_1[0xc]);
        uVar9 = extraout_ECX_01;
        uVar10 = extraout_EDX_01;
      }
      iVar8 = FUN_0082a298((int *)param_1[0x15],uVar10,uVar9);
      FUN_00825614(*(int **)(iVar8 + 0x14),0xffffff);
      FUN_00817c74(0,0,param_1[0xd],&local_2c.left,param_1[0xc]);
      pRVar13 = &local_2c;
      piVar7 = (int *)FUN_0082a298((int *)param_1[0x15],extraout_EDX_02,extraout_ECX_02);
      FUN_008259b8(piVar7,pRVar13);
      fStyle = 0;
      CVar4 = 0;
      CVar2 = 0xffffffff;
      dy = 0;
      dx = 0;
      iVar12 = 0;
      iVar11 = 0;
      piVar7 = (int *)FUN_0082a298((int *)param_1[0x15],extraout_EDX_03,extraout_ECX_03);
      pHVar5 = (HDC)FUN_00825ce8(piVar7);
      iVar8 = local_8;
      p_Var6 = (HIMAGELIST)FUN_00846ed4(param_1);
      ImageList_DrawEx(p_Var6,iVar8,pHVar5,iVar11,iVar12,dx,dy,CVar2,CVar4,fStyle);
      FUN_00817c74(param_7,param_6,param_7 + param_1[0xd],local_1c,param_6 + param_1[0xc]);
      piVar7 = (int *)FUN_0082a298((int *)param_1[0x15],extraout_EDX_04,extraout_ECX_04);
      local_c = (HDC)FUN_00825ce8(piVar7);
      FUN_00825614((int *)param_3[5],0xff000014);
      pHVar5 = (HDC)FUN_00825ce8(param_3);
      SetTextColor(pHVar5,0xffffff);
      SetBkColor(pHVar5,0);
      BitBlt(pHVar5,param_7 + 1,param_6 + 1,param_1[0xd],param_1[0xc],local_c,0,0,0xe20746);
      FUN_00825614((int *)param_3[5],0xff000010);
      pHVar5 = (HDC)FUN_00825ce8(param_3);
      SetTextColor(pHVar5,0xffffff);
      SetBkColor(pHVar5,0);
      BitBlt(pHVar5,param_7,param_6,param_1[0xd],param_1[0xc],local_c,0,0,0xe20746);
    }
    else {
      CVar2 = FUN_00846be8(param_1[0x12]);
      uVar3 = FUN_008471d0(param_1);
      CVar4 = FUN_00846be8(uVar3);
      iVar12 = 0;
      iVar11 = 0;
      pHVar5 = (HDC)FUN_00825ce8(param_3);
      iVar8 = local_8;
      p_Var6 = (HIMAGELIST)FUN_00846ed4(param_1);
      ImageList_DrawEx(p_Var6,iVar8,pHVar5,param_7,param_6,iVar11,iVar12,CVar4,CVar2,param_5);
    }
  }
  return;
}

