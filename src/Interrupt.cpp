#include <Interrupt.h>


CInterrupt::CInterrupt()
:
    m_mask {},
    m_status {}
{
}

void CInterrupt::Assert( const irq_t irq )
{
    m_status.word |= ( 1 << irq );
}

bool CInterrupt::IsPending() const
{
    return ( m_status.word & m_mask.word ) != 0;
}

void CInterrupt::WriteStatus( const uint16_t status )
{
    m_status.word &= ( status & 0x7FF );
}

void CInterrupt::WriteMask( const uint16_t mask )
{
    m_mask.word = mask & 0x7FF;
}