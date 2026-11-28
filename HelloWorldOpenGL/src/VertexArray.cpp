#pragma once

#include "VertexArray.h"
#include "Renderer.h"


VertexArray::VertexArray()
{
	glGenVertexArrays(1, &m_RendererID);
	glBindVertexArray(m_RendererID);
}

VertexArray::~VertexArray()
{
	glDeleteVertexArrays(1, &m_RendererID);
}

void VertexArray::AddBuffer(const VertexBuffer& vb, const VertexBufferLayout& layout)
{
	GLCall(Bind());
	GLCall(vb.Bind());
	const auto& elements = layout.GetElements();
	unsigned int offset = 0;
	for (unsigned int i = 0; i < elements.size(); i++)
	{
		const auto& element = elements[i];
		GLCall(glEnableVertexAttribArray(i));
		//GLCall(glVertexAttribPointer(i, 2, GL_FLOAT, GL_FALSE , 8, 0));
		GLCall(glVertexAttribPointer(i, element.count, element.type, element.normalized , layout.GetStride(), (const void*) offset));
		GLCall(offset += element.count * VertexBufferElement::GetSizeOfType(element.type));

	}
	

}

void VertexArray::Bind() const
{
	GLCall(glBindVertexArray(m_RendererID));
}

void VertexArray::Unbind() const
{
	glBindVertexArray(0);
}