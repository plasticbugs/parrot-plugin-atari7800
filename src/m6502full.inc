// license:BSD-3-Clause
// copyright-holders:Olivier Galibert
//
// The NMOS 6502's opcodes, a bus cycle a line, made by tools/a7800/m6502gen.py
// from MAME 0.288's src/devices/cpu/m6502/om6502.lst and dm6502.lst
// ("Verified with visual6502"). Don't edit: run the script again.

static M6502_HOT void adc_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	do_adc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void adc_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	if(page_changing(C.TMP, C.X)) {
		M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	}
	C.TMP += C.X;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	do_adc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void adc_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	}
	C.TMP += C.Y;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	do_adc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void adc_idx_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 += C.X;
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	do_adc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void adc_idy_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	if(page_changing(C.TMP, C.Y)) {
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	}
	C.TMP2 = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	do_adc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void adc_imm_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	do_adc(C.TMP);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void adc_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	do_adc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void adc_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 = M_RD((uint8_t)(C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	do_adc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void and_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void and_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	if(page_changing(C.TMP, C.X)) {
		M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	}
	C.TMP += C.X;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void and_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	}
	C.TMP += C.Y;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void and_imm_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.A &= C.TMP;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void and_idx_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 += C.X;
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void and_idy_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	if(page_changing(C.TMP, C.Y)) {
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	}
	C.TMP2 = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void and_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void and_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 = M_RD((uint8_t)(C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void asl_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = do_asl(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void asl_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP += C.X;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.TMP2 = do_asl(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	prefetch_end();
}

static M6502_HOT void asl_acc_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.A = do_asl(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void asl_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP2 = do_asl(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void asl_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = (uint8_t)(C.TMP+C.X);
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = do_asl(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void bcc_rel_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	if(!(C.P & F_C)) {
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
		if(page_changing(C.PC, (int8_t)(C.TMP))) {
			M_RDARG(set_l(C.PC, C.PC+(int8_t)(C.TMP)));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
		}
		C.PC += (int8_t)(C.TMP);
	}
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void bcs_rel_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	if(C.P & F_C) {
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
		if(page_changing(C.PC, (int8_t)(C.TMP))) {
			M_RDARG(set_l(C.PC, C.PC+(int8_t)(C.TMP)));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
		}
		C.PC += (int8_t)(C.TMP);
	}
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void beq_rel_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	if(C.P & F_Z) {
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
		if(page_changing(C.PC, (int8_t)(C.TMP))) {
			M_RDARG(set_l(C.PC, C.PC+(int8_t)(C.TMP)));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
		}
		C.PC += (int8_t)(C.TMP);
	}
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void bit_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	do_bit(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void bit_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	do_bit(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void bmi_rel_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	if(C.P & F_N) {
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
		if(page_changing(C.PC, (int8_t)(C.TMP))) {
			M_RDARG(set_l(C.PC, C.PC+(int8_t)(C.TMP)));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
		}
		C.PC += (int8_t)(C.TMP);
	}
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void bne_rel_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	if(!(C.P & F_Z)) {
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
		if(page_changing(C.PC, (int8_t)(C.TMP))) {
			M_RDARG(set_l(C.PC, C.PC+(int8_t)(C.TMP)));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
		}
		C.PC += (int8_t)(C.TMP);
	}
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void bpl_rel_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	if(!(C.P & F_N)) {
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
		if(page_changing(C.PC, (int8_t)(C.TMP))) {
			M_RDARG(set_l(C.PC, C.PC+(int8_t)(C.TMP)));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
		}
		C.PC += (int8_t)(C.TMP);
	}
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void brk_imp_full(void)
{
	// The 6502 bug when a nmi occurs in a brk is reproduced (case !irq_taken && nmi_pending)
	if(C.irq_taken) {
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	} else {
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
		C.PC++;
	}
	M_WR(C.SP, C.PC >> 8);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	dec_SP();
	M_WR(C.SP, C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	dec_SP();
	M_WR(C.SP, C.irq_taken ? C.P & ~F_B : C.P);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	dec_SP();
	if(C.nmi_pending) {
		(void)0;
		C.PC = M_RDARG(0xfffa);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
		C.PC = set_h(C.PC, M_RDARG(0xfffb));
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
		C.nmi_pending = false;
	} else {
		if(C.irq_taken)
			(void)0;
		C.PC = M_RDARG(0xfffe);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
		C.PC = set_h(C.PC, M_RDARG(0xffff));
	if(--C.icount <= 0) { C.inst_substate = 18; return; }
	}
	C.irq_taken = false;
	C.P |= F_I; // Do *not* move after the prefetch
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 20; return; }
	prefetch_end();
	C.inst_state = -1;
}

static M6502_HOT void bvc_rel_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	if(!(C.P & F_V)) {
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
		if(page_changing(C.PC, (int8_t)(C.TMP))) {
			M_RDARG(set_l(C.PC, C.PC+(int8_t)(C.TMP)));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
		}
		C.PC += (int8_t)(C.TMP);
	}
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void bvs_rel_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	if(C.P & F_V) {
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
		if(page_changing(C.PC, (int8_t)(C.TMP))) {
			M_RDARG(set_l(C.PC, C.PC+(int8_t)(C.TMP)));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
		}
		C.PC += (int8_t)(C.TMP);
	}
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void clc_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.P &= ~F_C;
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void cld_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.P &= ~F_D;
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void cli_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
	C.P &= ~F_I; // Do *not* move it before the prefetch
}

static M6502_HOT void clv_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.P &= ~F_V;
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void cmp_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void cmp_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	if(page_changing(C.TMP, C.X)) {
		M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	}
	C.TMP += C.X;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void cmp_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	}
	C.TMP += C.Y;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void cmp_idx_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 += C.X;
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void cmp_idy_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	if(page_changing(C.TMP, C.Y)) {
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	}
	C.TMP2 = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void cmp_imm_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	do_cmp(C.A, C.TMP);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void cmp_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void cmp_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 = M_RD((uint8_t)(C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void cpx_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	do_cmp(C.X, C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void cpx_imm_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	do_cmp(C.X, C.TMP);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void cpx_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	do_cmp(C.X, C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void cpy_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	do_cmp(C.Y, C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void cpy_imm_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	do_cmp(C.Y, C.TMP);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void cpy_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	do_cmp(C.Y, C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void dec_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2--;
	set_nz(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void dec_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP += C.X;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.TMP2--;
	set_nz(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	prefetch_end();
}

static M6502_HOT void dec_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP2--;
	set_nz(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void dec_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = (uint8_t)(C.TMP+C.X);
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2--;
	set_nz(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void dex_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.X--;
	set_nz(C.X);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void dey_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.Y--;
	set_nz(C.Y);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void eor_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void eor_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	if(page_changing(C.TMP, C.X)) {
		M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	}
	C.TMP += C.X;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void eor_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	}
	C.TMP += C.Y;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void eor_idx_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 += C.X;
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void eor_idy_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	if(page_changing(C.TMP, C.Y)) {
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	}
	C.TMP2 = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void eor_imm_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.A ^= C.TMP;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void eor_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void eor_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 = M_RD((uint8_t)(C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void inc_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2++;
	set_nz(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void inc_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP += C.X;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.TMP2++;
	set_nz(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	prefetch_end();
}

static M6502_HOT void inc_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP2++;
	set_nz(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void inc_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = (uint8_t)(C.TMP+C.X);
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2++;
	set_nz(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void inx_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.X++;
	set_nz(C.X);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void iny_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.Y++;
	set_nz(C.Y);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void jmp_adr_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC = C.TMP;
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void jmp_ind_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.PC = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.PC = set_h(C.PC, M_RD(set_l(C.TMP, C.TMP+1)));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void jsr_adr_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	M_WR(C.SP, C.PC>>8);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	dec_SP();
	M_WR(C.SP, C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	dec_SP();
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.PC = C.TMP;
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void lda_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.A = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void lda_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	if(page_changing(C.TMP, C.X)) {
		M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	}
	C.A = M_RD(C.TMP + C.X);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void lda_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	}
	C.A = M_RD(C.TMP + C.Y);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void lda_idx_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 += C.X;
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.A = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void lda_idy_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	if(page_changing(C.TMP, C.Y)) {
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	}
	C.A = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void lda_imm_full(void)
{
	C.A = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void lda_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.A = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void lda_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.A = M_RD((uint8_t)(C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void ldx_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.X = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	set_nz(C.X);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void ldx_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	}
	C.X = M_RD(C.TMP + C.Y);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	set_nz(C.X);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void ldx_imm_full(void)
{
	C.X = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	set_nz(C.X);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void ldx_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.X = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	set_nz(C.X);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void ldx_zpy_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.X = M_RD((uint8_t)(C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	set_nz(C.X);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void ldy_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.Y = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	set_nz(C.Y);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void ldy_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	if(page_changing(C.TMP, C.X)) {
		M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	}
	C.TMP += C.X;
	C.Y = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	set_nz(C.Y);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void ldy_imm_full(void)
{
	C.Y = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	set_nz(C.Y);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void ldy_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.Y = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	set_nz(C.Y);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void ldy_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.Y = M_RD((uint8_t)(C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	set_nz(C.Y);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void lsr_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = do_lsr(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void lsr_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP += C.X;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.TMP2 = do_lsr(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	prefetch_end();
}

static M6502_HOT void lsr_acc_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.A = do_lsr(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void lsr_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP2 = do_lsr(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void lsr_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = (uint8_t)(C.TMP+C.X);
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = do_lsr(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void nop_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void ora_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void ora_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	if(page_changing(C.TMP, C.X)) {
		M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	}
	C.TMP += C.X;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void ora_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	}
	C.TMP += C.Y;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void ora_imm_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.A |= C.TMP;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void ora_idx_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 += C.X;
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void ora_idy_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	if(page_changing(C.TMP, C.Y)) {
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	}
	C.TMP2 = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void ora_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void ora_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 = M_RD((uint8_t)(C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void pha_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	M_WR(C.SP, C.A);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	dec_SP();
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void php_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	M_WR(C.SP, C.P);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	dec_SP();
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void pla_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	inc_SP();
	C.A = M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void plp_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	inc_SP();
	C.TMP = M_RD(C.SP) | (F_B|F_E);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
	C.P = C.TMP; // Do *not* move it before the prefetch
}

static M6502_HOT void rol_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = do_rol(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void rol_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP += C.X;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.TMP2 = do_rol(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	prefetch_end();
}

static M6502_HOT void rol_acc_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.A = do_rol(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void rol_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP2 = do_rol(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void rol_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = (uint8_t)(C.TMP+C.X);
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = do_rol(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void ror_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = do_ror(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void ror_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP += C.X;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.TMP2 = do_ror(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	prefetch_end();
}

static M6502_HOT void ror_acc_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.A = do_ror(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void ror_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP2 = do_ror(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void ror_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = (uint8_t)(C.TMP+C.X);
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = do_ror(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void rti_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	inc_SP();
	C.P = M_RD(C.SP) | (F_B|F_E);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	inc_SP();
	C.PC = M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	inc_SP();
	C.PC = set_h(C.PC, M_RD(C.SP));
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void rts_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	inc_SP();
	C.PC = M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	inc_SP();
	C.PC = set_h(C.PC, M_RD(C.SP));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.PC++;
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void sbc_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	do_sbc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void sbc_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	if(page_changing(C.TMP, C.X)) {
		M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	}
	C.TMP += C.X;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	do_sbc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void sbc_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	}
	C.TMP += C.Y;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	do_sbc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void sbc_idx_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 += C.X;
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	do_sbc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void sbc_idy_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	if(page_changing(C.TMP, C.Y)) {
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	}
	C.TMP2 = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	do_sbc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void sbc_imm_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	do_sbc(C.TMP);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void sbc_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	do_sbc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void sbc_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 = M_RD((uint8_t)(C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	do_sbc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void sec_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.P |= F_C;
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void sed_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.P |= F_D;
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void sei_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
	C.P |= F_I; // Do *not* move it before the prefetch
}

static M6502_HOT void sta_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_WR(C.TMP, C.A);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void sta_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP+C.X, C.A);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void sta_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP+C.Y, C.A);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void sta_idx_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 += C.X;
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP, C.A);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void sta_idy_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP+C.Y, C.A);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void sta_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_WR(C.TMP, C.A);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void sta_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	M_WR((uint8_t)(C.TMP+C.X), C.A);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void stx_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_WR(C.TMP, C.X);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void stx_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_WR(C.TMP, C.X);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void stx_zpy_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	M_WR((uint8_t)(C.TMP+C.Y), C.X);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void sty_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_WR(C.TMP, C.Y);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void sty_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_WR(C.TMP, C.Y);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void sty_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	M_WR((uint8_t)(C.TMP+C.X), C.Y);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void tax_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.X = C.A;
	set_nz(C.X);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void tay_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.Y = C.A;
	set_nz(C.Y);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void tsx_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.X = C.SP;
	set_nz(C.X);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void txa_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.A = C.X;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void txs_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.SP = set_l(C.SP, C.X);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void tya_imp_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.A = C.Y;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void reset_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	dec_SP();
	M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	dec_SP();
	M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	dec_SP();
	C.P |= F_I;
	C.PC = M_RDARG(0xfffc);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	C.PC = set_h(C.PC, M_RDARG(0xfffd));
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	prefetch_end();
	C.inst_state = -1;
}

static M6502_HOT void dcp_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2--;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void dcp_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP += C.X;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.TMP2--;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	prefetch_end();
}

static M6502_HOT void dcp_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP += C.Y;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.TMP2--;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	prefetch_end();
}

static M6502_HOT void dcp_idx_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 += C.X;
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	C.TMP2--;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	prefetch_end();
}

static M6502_HOT void dcp_idy_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP += C.Y;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	C.TMP2--;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	prefetch_end();
}

static M6502_HOT void dcp_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP2--;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void dcp_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = (uint8_t)(C.TMP+C.X);
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2--;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void isb_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2++;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	do_sbc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void isb_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP += C.X;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.TMP2++;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	do_sbc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	prefetch_end();
}

static M6502_HOT void isb_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP += C.Y;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.TMP2++;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	do_sbc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	prefetch_end();
}

static M6502_HOT void isb_idx_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 += C.X;
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	C.TMP2++;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	do_sbc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	prefetch_end();
}

static M6502_HOT void isb_idy_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP += C.Y;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	C.TMP2++;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	do_sbc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	prefetch_end();
}

static M6502_HOT void isb_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP2++;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	do_sbc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void isb_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = (uint8_t)(C.TMP+C.X);
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2++;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	do_sbc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void lax_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.A = C.X = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void lax_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	}
	C.A = C.X = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void lax_idx_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 += C.X;
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.A = C.X = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void lax_idy_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	if(page_changing(C.TMP, C.Y)) {
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	}
	C.A = C.X = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void lax_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.A = C.X = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void lax_zpy_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = (uint8_t)(C.TMP+C.Y);
	C.A = C.X = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void rla_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = do_rol(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void rla_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP += C.X;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.TMP2 = do_rol(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	prefetch_end();
}

static M6502_HOT void rla_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP += C.Y;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.TMP2 = do_rol(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	prefetch_end();
}

static M6502_HOT void rla_idx_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 += C.X;
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	C.TMP2 = do_rol(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	prefetch_end();
}

static M6502_HOT void rla_idy_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP += C.Y;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	C.TMP2 = do_rol(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	prefetch_end();
}

static M6502_HOT void rla_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP2 = do_rol(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void rla_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = (uint8_t)(C.TMP+C.X);
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = do_rol(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void rra_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = do_ror(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	do_adc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void rra_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP += C.X;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.TMP2 = do_ror(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	do_adc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	prefetch_end();
}

static M6502_HOT void rra_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP += C.Y;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.TMP2 = do_ror(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	do_adc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	prefetch_end();
}

static M6502_HOT void rra_idx_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 += C.X;
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	C.TMP2 = do_ror(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	do_adc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	prefetch_end();
}

static M6502_HOT void rra_idy_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP += C.Y;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	C.TMP2 = do_ror(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	do_adc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	prefetch_end();
}

static M6502_HOT void rra_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP2 = do_ror(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	do_adc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void rra_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = (uint8_t)(C.TMP+C.X);
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = do_ror(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	do_adc(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void sax_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = C.A & C.X;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void sax_idx_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 += C.X;
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = C.A & C.X;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void sax_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = C.A & C.X;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void sax_zpy_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = (uint8_t)(C.TMP+C.Y);
	C.TMP2 = C.A & C.X;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void sbx_imm_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.X &= C.A;
	if(C.X < C.TMP2)
		C.P &= ~F_C;
	else
		C.P |= F_C;
	C.X -= C.TMP2;
	set_nz(C.X);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void sha_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP2 = C.A & C.X & ((C.TMP >> 8)+1);
	if(page_changing(C.TMP, C.Y))
		C.TMP = set_h(C.TMP+C.Y, C.TMP2);
	else
		C.TMP += C.Y;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void sha_idy_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = C.A & C.X & ((C.TMP >> 8)+1);
	if(page_changing(C.TMP, C.Y))
		C.TMP = set_h(C.TMP+C.Y, C.TMP2);
	else
		C.TMP += C.Y;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void shs_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.SP = set_l(C.SP, C.A & C.X);
	C.TMP2 = C.A & C.X & ((C.TMP >> 8)+1);
	if(page_changing(C.TMP, C.Y))
		C.TMP = set_h(C.TMP+C.Y, C.TMP2);
	else
		C.TMP += C.Y;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void shx_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP2 = C.X & ((C.TMP >> 8)+1);
	if(page_changing(C.TMP, C.Y))
		C.TMP = set_h(C.TMP+C.Y, C.TMP2);
	else
		C.TMP += C.Y;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void shy_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP2 = C.Y & ((C.TMP >> 8)+1);
	if(page_changing(C.TMP, C.X))
		C.TMP = set_h(C.TMP+C.X, C.TMP2);
	else
		C.TMP += C.X;
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void slo_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = do_asl(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void slo_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP += C.X;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.TMP2 = do_asl(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	prefetch_end();
}

static M6502_HOT void slo_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP += C.Y;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.TMP2 = do_asl(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	prefetch_end();
}

static M6502_HOT void slo_idx_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 += C.X;
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	C.TMP2 = do_asl(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	prefetch_end();
}

static M6502_HOT void slo_idy_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP += C.Y;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	C.TMP2 = do_asl(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	prefetch_end();
}

static M6502_HOT void slo_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP2 = do_asl(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void slo_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = (uint8_t)(C.TMP+C.X);
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = do_asl(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void sre_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = do_lsr(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void sre_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP += C.X;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.TMP2 = do_lsr(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	prefetch_end();
}

static M6502_HOT void sre_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP += C.Y;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.TMP2 = do_lsr(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	prefetch_end();
}

static M6502_HOT void sre_idx_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP2 += C.X;
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	C.TMP2 = do_lsr(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	prefetch_end();
}

static M6502_HOT void sre_idy_full(void)
{
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP += C.Y;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	C.TMP2 = do_lsr(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	prefetch_end();
}

static M6502_HOT void sre_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	C.TMP2 = do_lsr(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void sre_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.TMP = (uint8_t)(C.TMP+C.X);
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.TMP2 = do_lsr(C.TMP2);
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	prefetch_end();
}

static M6502_HOT void anc_imm_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.A &= C.TMP;
	set_nz(C.A);
	if(C.A & 0x80)
		C.P |= F_C;
	else
		C.P &= ~F_C;
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void ane_imm_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.A &= C.TMP & C.X;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void asr_imm_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.A = do_lsr(C.A & C.TMP);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void arr_imm_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.A &= C.TMP;
	do_arr();
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void las_aby_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	}
	C.TMP2 = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	C.A = C.TMP2 | 0x51;
	C.X = 0xff;
	set_nz(C.TMP2);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void lxa_imm_full(void)
{
	C.A = C.X = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	set_nz(C.A);
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void nop_aba_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void nop_abx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	C.PC++;
	if(page_changing(C.TMP, C.X)) {
		M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	}
	M_RD(C.TMP + C.X);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	prefetch_end();
}

static M6502_HOT void nop_imm_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_end();
}

static M6502_HOT void nop_zpg_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_end();
}

static M6502_HOT void nop_zpx_full(void)
{
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	M_RD((uint8_t)(C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	prefetch_start();
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	prefetch_end();
}

static M6502_HOT void kil_non_full(void)
{
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	C.PC++;
	M_RD(0xffff);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	M_RD(0xfffe);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	M_RD(0xfffe);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	for(;;) {
		M_RD(0xffff);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	}
}

static void (*const m6502_full[257])(void) = {
	brk_imp_full,
	ora_idx_full,
	kil_non_full,
	slo_idx_full,
	nop_zpg_full,
	ora_zpg_full,
	asl_zpg_full,
	slo_zpg_full,
	php_imp_full,
	ora_imm_full,
	asl_acc_full,
	anc_imm_full,
	nop_aba_full,
	ora_aba_full,
	asl_aba_full,
	slo_aba_full,
	bpl_rel_full,
	ora_idy_full,
	kil_non_full,
	slo_idy_full,
	nop_zpx_full,
	ora_zpx_full,
	asl_zpx_full,
	slo_zpx_full,
	clc_imp_full,
	ora_aby_full,
	nop_imp_full,
	slo_aby_full,
	nop_abx_full,
	ora_abx_full,
	asl_abx_full,
	slo_abx_full,
	jsr_adr_full,
	and_idx_full,
	kil_non_full,
	rla_idx_full,
	bit_zpg_full,
	and_zpg_full,
	rol_zpg_full,
	rla_zpg_full,
	plp_imp_full,
	and_imm_full,
	rol_acc_full,
	anc_imm_full,
	bit_aba_full,
	and_aba_full,
	rol_aba_full,
	rla_aba_full,
	bmi_rel_full,
	and_idy_full,
	kil_non_full,
	rla_idy_full,
	nop_zpx_full,
	and_zpx_full,
	rol_zpx_full,
	rla_zpx_full,
	sec_imp_full,
	and_aby_full,
	nop_imp_full,
	rla_aby_full,
	nop_abx_full,
	and_abx_full,
	rol_abx_full,
	rla_abx_full,
	rti_imp_full,
	eor_idx_full,
	kil_non_full,
	sre_idx_full,
	nop_zpg_full,
	eor_zpg_full,
	lsr_zpg_full,
	sre_zpg_full,
	pha_imp_full,
	eor_imm_full,
	lsr_acc_full,
	asr_imm_full,
	jmp_adr_full,
	eor_aba_full,
	lsr_aba_full,
	sre_aba_full,
	bvc_rel_full,
	eor_idy_full,
	kil_non_full,
	sre_idy_full,
	nop_zpx_full,
	eor_zpx_full,
	lsr_zpx_full,
	sre_zpx_full,
	cli_imp_full,
	eor_aby_full,
	nop_imp_full,
	sre_aby_full,
	nop_abx_full,
	eor_abx_full,
	lsr_abx_full,
	sre_abx_full,
	rts_imp_full,
	adc_idx_full,
	kil_non_full,
	rra_idx_full,
	nop_zpg_full,
	adc_zpg_full,
	ror_zpg_full,
	rra_zpg_full,
	pla_imp_full,
	adc_imm_full,
	ror_acc_full,
	arr_imm_full,
	jmp_ind_full,
	adc_aba_full,
	ror_aba_full,
	rra_aba_full,
	bvs_rel_full,
	adc_idy_full,
	kil_non_full,
	rra_idy_full,
	nop_zpx_full,
	adc_zpx_full,
	ror_zpx_full,
	rra_zpx_full,
	sei_imp_full,
	adc_aby_full,
	nop_imp_full,
	rra_aby_full,
	nop_abx_full,
	adc_abx_full,
	ror_abx_full,
	rra_abx_full,
	nop_imm_full,
	sta_idx_full,
	nop_imm_full,
	sax_idx_full,
	sty_zpg_full,
	sta_zpg_full,
	stx_zpg_full,
	sax_zpg_full,
	dey_imp_full,
	nop_imm_full,
	txa_imp_full,
	ane_imm_full,
	sty_aba_full,
	sta_aba_full,
	stx_aba_full,
	sax_aba_full,
	bcc_rel_full,
	sta_idy_full,
	kil_non_full,
	sha_idy_full,
	sty_zpx_full,
	sta_zpx_full,
	stx_zpy_full,
	sax_zpy_full,
	tya_imp_full,
	sta_aby_full,
	txs_imp_full,
	shs_aby_full,
	shy_abx_full,
	sta_abx_full,
	shx_aby_full,
	sha_aby_full,
	ldy_imm_full,
	lda_idx_full,
	ldx_imm_full,
	lax_idx_full,
	ldy_zpg_full,
	lda_zpg_full,
	ldx_zpg_full,
	lax_zpg_full,
	tay_imp_full,
	lda_imm_full,
	tax_imp_full,
	lxa_imm_full,
	ldy_aba_full,
	lda_aba_full,
	ldx_aba_full,
	lax_aba_full,
	bcs_rel_full,
	lda_idy_full,
	kil_non_full,
	lax_idy_full,
	ldy_zpx_full,
	lda_zpx_full,
	ldx_zpy_full,
	lax_zpy_full,
	clv_imp_full,
	lda_aby_full,
	tsx_imp_full,
	las_aby_full,
	ldy_abx_full,
	lda_abx_full,
	ldx_aby_full,
	lax_aby_full,
	cpy_imm_full,
	cmp_idx_full,
	nop_imm_full,
	dcp_idx_full,
	cpy_zpg_full,
	cmp_zpg_full,
	dec_zpg_full,
	dcp_zpg_full,
	iny_imp_full,
	cmp_imm_full,
	dex_imp_full,
	sbx_imm_full,
	cpy_aba_full,
	cmp_aba_full,
	dec_aba_full,
	dcp_aba_full,
	bne_rel_full,
	cmp_idy_full,
	kil_non_full,
	dcp_idy_full,
	nop_zpx_full,
	cmp_zpx_full,
	dec_zpx_full,
	dcp_zpx_full,
	cld_imp_full,
	cmp_aby_full,
	nop_imp_full,
	dcp_aby_full,
	nop_abx_full,
	cmp_abx_full,
	dec_abx_full,
	dcp_abx_full,
	cpx_imm_full,
	sbc_idx_full,
	nop_imm_full,
	isb_idx_full,
	cpx_zpg_full,
	sbc_zpg_full,
	inc_zpg_full,
	isb_zpg_full,
	inx_imp_full,
	sbc_imm_full,
	nop_imp_full,
	sbc_imm_full,
	cpx_aba_full,
	sbc_aba_full,
	inc_aba_full,
	isb_aba_full,
	beq_rel_full,
	sbc_idy_full,
	kil_non_full,
	isb_idy_full,
	nop_zpx_full,
	sbc_zpx_full,
	inc_zpx_full,
	isb_zpx_full,
	sed_imp_full,
	sbc_aby_full,
	nop_imp_full,
	isb_aby_full,
	nop_abx_full,
	sbc_abx_full,
	inc_abx_full,
	isb_abx_full,
	reset_full
};
