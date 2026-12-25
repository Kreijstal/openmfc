#pragma once
// Tells the data recovery handler of the application what happens to a
// document. Without a handler the functions do nothing.
class CDocument;

namespace openmfc::detail::recovery {
void DocumentOpened(CDocument* document);
void DocumentSaved(CDocument* document);
void DocumentClosed(CDocument* document);
void DocumentIdle(CDocument* document);
// The restart manager is ending the program, so nobody can answer questions.
bool IsShutdown();
}
