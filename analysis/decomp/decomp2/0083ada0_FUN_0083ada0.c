// 0083ada0 FUN_0083ada0 size=471

undefined4 FUN_0083ada0(int *param_1,int *param_2,int param_3,undefined1 param_4)

{
  HWND pHVar1;
  int iVar2;
  int iVar3;
  undefined3 extraout_var;
  undefined3 uVar5;
  undefined4 uVar4;
  int *piVar6;
  int *in_FS_OFFSET;
  byte bVar7;
  int aiStackY_1814 [1517];
  tagPOINT *ptVar8;
  HWND hWndTo;
  LONG *pLVar9;
  UINT UVar10;
  LONG local_38;
  int aiStack_34 [4];
  int local_24;
  tagPOINT local_20;
  int aiStack_18 [2];
  int *local_10;
  char local_9;
  int local_8;
  
  bVar7 = 0;
  local_8 = param_3;
  if ((param_2 == (int *)0x0) || (param_2 == (int *)0xffffffff)) {
    iVar2 = param_1[0x28];
    if (((iVar2 == 0) || (*(char *)(iVar2 + 0x1a7) == '\0')) || (*(int *)(iVar2 + 0x17c) == 0)) {
      FUN_00817c4c(param_1[0x10],param_1[0x11],aiStack_34 + 3);
      local_20.x = aiStack_34[3];
      local_20.y = local_24;
      if ((int *)param_1[0xc] != (int *)0x0) {
        FUN_00839bd4((int *)param_1[0xc],&local_20.x,aiStack_34 + 3);
        local_20.x = aiStack_34[3];
        local_20.y = local_24;
      }
    }
    else {
      (**(code **)(**(int **)(iVar2 + 0x17c) + 0x14))(*(int **)(iVar2 + 0x17c),param_1,&local_20);
      UVar10 = 2;
      ptVar8 = &local_20;
      hWndTo = (HWND)0x0;
      pHVar1 = (HWND)FUN_00840888((int *)param_1[0x28]);
      MapWindowPoints(pHVar1,hWndTo,ptVar8,UVar10);
    }
    iVar2 = FUN_0083a03c((int)param_1);
    pLVar9 = &local_38;
    iVar3 = FUN_0083a050((int)param_1);
    FUN_00817c9c(local_20.x,local_20.y,iVar3,pLVar9,iVar2);
    local_20.x = local_38;
    aiStack_18[(uint)bVar7 * -2 + -1] = aiStack_34[(uint)bVar7 * -2];
    aiStack_18[(uint)bVar7 * -2 + (uint)bVar7 * -2] =
         aiStack_34[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
    (aiStack_18 + (uint)bVar7 * -2 + (uint)bVar7 * -2)[(uint)bVar7 * -2 + 1] =
         (aiStack_34 + (uint)bVar7 * -2 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1];
    local_9 = FUN_0083af80(param_1,&local_20.x);
    uVar5 = extraout_var;
    goto LAB_0083af72;
  }
  iVar2 = FUN_0083b288(param_1);
  if (param_1[0x28] == 0) {
LAB_0083aea5:
    uVar5 = (undefined3)((uint)iVar2 >> 8);
    local_9 = '\x01';
  }
  else {
    iVar2 = FUN_00803d80((int *)param_1[0x28],param_2,param_1);
    if ((char)iVar2 != '\0') goto LAB_0083aea5;
    local_9 = '\0';
    uVar5 = 0;
  }
  if (local_9 != '\0') {
    local_10 = FUN_008377d0((int *)PTR_PTR_00835224,'\x01',(int)param_1);
    *in_FS_OFFSET = (int)(aiStackY_1814 + 0x5f1);
    if ((int *)param_1[0x28] == (int *)0x0) {
      pHVar1 = (HWND)0x0;
    }
    else {
      pHVar1 = (HWND)FUN_00840888((int *)param_1[0x28]);
    }
    FUN_00839a5c((int)param_1,&local_20.x);
    if (pHVar1 != (HWND)0x0) {
      MapWindowPoints(pHVar1,(HWND)0x0,&local_20,2);
    }
    local_10[1] = (int)param_2;
    *(undefined1 *)(local_10 + 0x15) = param_4;
    local_10[0x16] = local_8;
    piVar6 = local_10 + (uint)bVar7 * -2 + 0x12;
    local_10[0x11] = local_20.x;
    *piVar6 = aiStack_18[(uint)bVar7 * -2 + -1];
    piVar6[(uint)bVar7 * -2 + 1] = aiStack_18[(uint)bVar7 * -2 + (uint)bVar7 * -2];
    (piVar6 + (uint)bVar7 * -2 + 1)[(uint)bVar7 * -2 + 1] =
         (aiStack_18 + (uint)bVar7 * -2 + (uint)bVar7 * -2)[(uint)bVar7 * -2 + 1];
    UVar10 = 1;
    ptVar8 = &local_20;
    pHVar1 = (HWND)FUN_00840888(param_2);
    MapWindowPoints((HWND)0x0,pHVar1,ptVar8,UVar10);
    FUN_00803d80(param_2,local_10,local_20.x);
    *in_FS_OFFSET = local_20.y;
    uVar4 = FUN_00803b84(local_10);
    return uVar4;
  }
LAB_0083af72:
  return CONCAT31(uVar5,local_9);
}

