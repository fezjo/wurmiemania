// 00804190 FUN_00804190 size=358

undefined4 FUN_00804190(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined4 uVar5;
  int *piVar6;
  byte *pbVar7;
  int iVar8;
  int unaff_ESI;
  int iVar9;
  bool bVar10;
  int *in_stack_00000004;
  int in_stack_00000008;
  int aiStackY_34 [3];
  undefined4 uStackY_28;
  int *piStackY_24;
  
  if ((in_stack_00000004[1] & 6U) == 0) {
    if (*in_stack_00000004 == 0xeedfade) {
      iVar3 = *(int *)in_stack_00000004[6];
    }
    else {
      FUN_00803ab0();
      if (DAT_008c500c == (code *)0x0) {
        return 1;
      }
      iVar3 = (*DAT_008c500c)();
      if (iVar3 == 0) {
        return 1;
      }
    }
    iVar8 = *(int *)(*(int *)(in_stack_00000008 + 4) + 5);
    piVar6 = (int *)(*(int *)(in_stack_00000008 + 4) + 9);
    do {
      piVar4 = (int *)*piVar6;
      if (piVar4 == (int *)0x0) {
LAB_00804229:
        if (*in_stack_00000004 == 0xeedfade) {
          if ((DAT_008c2030 < 2) || (DAT_008c202c != '\0')) goto LAB_008042a3;
          piStackY_24 = (int *)0x80429b;
          iVar3 = UnhandledExceptionFilter((_EXCEPTION_POINTERS *)(aiStackY_34 + 10));
        }
        else {
          uVar5 = (*DAT_008c5010)();
          FUN_00803f7c(uVar5);
          if ((DAT_008c2030 == 0) || (DAT_008c202c != '\0')) goto LAB_008042a3;
          iVar3 = UnhandledExceptionFilter((_EXCEPTION_POINTERS *)(aiStackY_34 + 10));
        }
        if (iVar3 == 0) {
          return 1;
        }
LAB_008042a3:
        in_stack_00000004[1] = in_stack_00000004[1] | 2;
        uStackY_28 = 0;
        aiStackY_34[1] = 0x8042c4;
        aiStackY_34[0] = in_stack_00000008;
        piStackY_24 = piVar6;
        (*DAT_008c5018)();
        iVar3 = aiStackY_34[0];
        aiStackY_34[0] = 0x8042ce;
        piVar6 = FUN_00806a04();
        aiStackY_34[0] = *piVar6;
        *piVar6 = (int)aiStackY_34;
        *(undefined1 **)(unaff_ESI + 4) = &LAB_008042f0;
        FUN_00803fb8();
                    /* WARNING: Could not recover jumptable at 0x008042ed. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        uVar5 = (**(code **)(iVar3 + 4))();
        return uVar5;
      }
      iVar9 = iVar3;
      while( true ) {
        iVar2 = *piVar4;
        if (iVar2 == iVar9) goto LAB_00804229;
        if (*(int *)(iVar2 + -0x28) == *(int *)(iVar9 + -0x28)) {
          bVar1 = **(byte **)(iVar2 + -0x2c);
          if (bVar1 == **(byte **)(iVar9 + -0x2c)) {
            pbVar7 = *(byte **)(iVar9 + -0x2c) + 1;
            bVar10 = pbVar7 == (byte *)0x0;
            FUN_008030ec((int *)(*(byte **)(iVar2 + -0x2c) + 1),(int *)pbVar7,(uint)bVar1);
            if (bVar10) goto LAB_00804229;
          }
        }
        piVar4 = (int *)*piVar6;
        if (*(int **)(iVar9 + -0x24) == (int *)0x0) break;
        iVar9 = **(int **)(iVar9 + -0x24);
      }
      piVar6 = piVar6 + 2;
      iVar8 = iVar8 + -1;
    } while (iVar8 != 0);
  }
  return 1;
}

