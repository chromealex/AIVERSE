import { Component, Fragment, useSyncExternalStore, type ReactNode } from 'react';
import { contributionRevision, slotContributions, subscribeContributions } from '../contributions';

/** Re-renders when any contribution changes (a plugin enabled, disabled or reloaded). */
export function useContributionRevision(): number {
  return useSyncExternalStore(subscribeContributions, contributionRevision, contributionRevision);
}

/** One failing contribution hides itself; it never takes the host window down. */
class ContributionBoundary extends Component<{ id: string; children: ReactNode }, { failed: boolean }> {
  state = { failed: false };
  static getDerivedStateFromError() { return { failed: true }; }
  componentDidCatch(error: unknown) { console.warn('Studio contribution failed: ' + this.props.id, error); }
  render() { return this.state.failed ? null : this.props.children; }
}

/** Named place inside a Studio window where registered contributions render, in order. */
export function ExtensionSlot<P>({ slot, props }: { slot: string; props: P }) {
  useContributionRevision();
  const list = slotContributions(slot);
  if (!list.length) return null;
  return <>{list.map(entry => <Fragment key={entry.key}>
    <ContributionBoundary id={entry.key}>{(entry.render as (p: P) => ReactNode)(props)}</ContributionBoundary>
  </Fragment>)}</>;
}
