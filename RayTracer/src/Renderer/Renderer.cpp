
#include "Renderer.h"

Renderer::Renderer(int width, int height)
{
	// Create texture
	glGenTextures(1, &m_TextureID);
	glBindTexture(GL_TEXTURE_2D, m_TextureID);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr );

	// Create framebuffer
	glGenFramebuffers(1, &m_FBO);
	glBindFramebuffer(GL_READ_FRAMEBUFFER, m_FBO);

	glFramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_TextureID, 0 );

	glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
}

Renderer::~Renderer()
{
	if (m_FBO)
		glDeleteFramebuffers(1, &m_FBO);

	if (m_TextureID)
		glDeleteTextures(1, &m_TextureID);
}

void Renderer::Render(const Frame& frame)
{
	// Upload CPU pixel buffer to GPU texture
	glBindTexture(GL_TEXTURE_2D, m_TextureID);

	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, frame.width, frame.height, GL_RGBA, GL_UNSIGNED_BYTE, frame.pixelBuffer.data() );

	// Copy texture to the default framebuffer
	glBindFramebuffer(GL_READ_FRAMEBUFFER, m_FBO);

	glBlitFramebuffer(
		0, 0, frame.width, frame.height,
		0, 0, frame.width, frame.height,
		GL_COLOR_BUFFER_BIT,
		GL_NEAREST
	);

	glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
}
