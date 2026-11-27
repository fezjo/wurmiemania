// 00804cb4 FUN_00804cb4 size=137

void FUN_00804cb4(int *param_1,int param_2)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined4 *puVar6;
  int iVar7;
  int *piVar8;
  code *UNRECOVERED_JUMPTABLE;
  undefined4 *puStack_18;
  
  iVar7 = 0;
  iVar1 = *(int *)((int)register0x00000010 + param_2 * 4);
  if ((iVar1 == 0) || (*param_1 != iVar1)) {
    uVar3 = 0;
    iVar5 = param_2;
  }
  else {
    uVar3 = *(uint *)(iVar1 + -4);
    iVar5 = param_2 + -1;
    iVar7 = iVar1;
  }
  do {
    iVar1 = *(int *)((int)register0x00000010 + iVar5 * 4);
    if ((iVar1 != 0) && (uVar3 = uVar3 + *(int *)(iVar1 + -4), iVar7 == iVar1)) {
      iVar7 = 0;
    }
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  if (iVar7 == 0) {
    puVar4 = FUN_008049f8(uVar3);
    piVar8 = (int *)0x0;
    puStack_18 = puVar4;
  }
  else {
    iVar1 = *(int *)(iVar7 + -4);
    FUN_00804f80(param_1,uVar3);
    param_2 = param_2 + -1;
    puVar4 = (undefined4 *)(iVar1 + *param_1);
    piVar8 = param_1;
    puStack_18 = (undefined4 *)*param_1;
  }
  do {
    puVar2 = *(undefined4 **)((int)register0x00000010 + param_2 * 4);
    puVar6 = puVar4;
    if (puVar2 != (undefined4 *)0x0) {
      puVar6 = (undefined4 *)((int)puVar4 + puVar2[-1]);
      FUN_00802944(puVar2,puVar4,puVar2[-1]);
    }
    param_2 = param_2 + -1;
    puVar4 = puVar6;
  } while (param_2 != 0);
  if (piVar8 == (int *)0x0) {
    if (puStack_18 != (undefined4 *)0x0) {
      puStack_18[-2] = puStack_18[-2] + -1;
    }
    FUN_00804988(param_1,puStack_18);
  }
                    /* WARNING: Could not recover jumptable at 0x00804d3b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(UNRECOVERED_JUMPTABLE);
  return;
}

