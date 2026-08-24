#include "stdafx.h"
#include "microsip.h"
#include "AccountSelectDlg.h"
#include "global.h"
#include "settings.h"
#include "langpack.h"
#include "MSIP.h"

CAccountSelectDlg::CAccountSelectDlg(CWnd* pParent /*=NULL*/)
	: CBaseDialog(CAccountSelectDlg::IDD, pParent)
	, m_selectedAccountId(-1)
	, m_includeLocal(false)
{
}

CAccountSelectDlg::~CAccountSelectDlg()
{
}

void CAccountSelectDlg::DoDataExchange(CDataExchange* pDX)
{
	CBaseDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_NUMBER, m_comboAccounts);
}

BEGIN_MESSAGE_MAP(CAccountSelectDlg, CBaseDialog)
	ON_BN_CLICKED(IDOK, &CAccountSelectDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CAccountSelectDlg::OnBnClickedCancel)
END_MESSAGE_MAP()

BOOL CAccountSelectDlg::OnInitDialog()
{
	CBaseDialog::OnInitDialog();
	TranslateDialog(this->m_hWnd);

	for (int i = 0; i < m_accounts.GetSize(); i++) {
		const Account& acc = m_accounts[i];
		CString display;
		if (!acc.label.IsEmpty()) {
			display = acc.label;
		}
		else if (!acc.displayName.IsEmpty()) {
			display = acc.displayName;
		}
		else if (!acc.username.IsEmpty()) {
			display = acc.username;
		}
		else {
			display.Format(_T("Account %d"), i + 1);
		}
		if (!acc.domain.IsEmpty()) {
			display += _T(" (") + acc.domain + _T(")");
		}
		int idx = m_comboAccounts.AddString(display);
		bool isLocal = m_includeLocal && i == m_accounts.GetSize() - 1;
		m_comboAccounts.SetItemData(idx, isLocal ? 0 : i + 1);
	}

	if (m_comboAccounts.GetCount() > 0) {
		m_comboAccounts.SetCurSel(0);
	}

	return TRUE;
}

void CAccountSelectDlg::OnBnClickedOk()
{
	int sel = m_comboAccounts.GetCurSel();
	if (sel != CB_ERR) {
		m_selectedAccountId = m_comboAccounts.GetItemData(sel);
	}
	OnOK();
}

void CAccountSelectDlg::OnBnClickedCancel()
{
	m_selectedAccountId = -1;
	OnCancel();
}