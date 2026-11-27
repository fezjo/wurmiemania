// 0080d05c FUN_0080d05c size=53

PCNZCH FUN_0080d05c(undefined *param_1,undefined *param_2)

{
  char *pcVar1;
  byte *pbVar2;
  PCNZCH pCVar3;
  PCNZCH pCVar4;
  
  pCVar4 = (PCNZCH)0x0;
  pcVar1 = FUN_00804df4(param_1);
  pbVar2 = FUN_00804df4(param_2);
  pCVar3 = FUN_0080d120(pbVar2,pcVar1);
  if (pCVar3 != (PCNZCH)0x0) {
    pCVar4 = pCVar3 + (1 - (int)pbVar2);
  }
  return pCVar4;
}

